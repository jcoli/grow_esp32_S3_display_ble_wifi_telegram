#include "uart_protocol.h"
#include "uart_hal.h"
#include "greenhouse_instance.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// ===================== Buffers circulares =====================
typedef struct {
    uint8_t  buf[UART_RX_BUFFER_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
} RingBuffer;

static RingBuffer rx_ring;
static RingBuffer tx_ring;

static inline bool rb_is_empty(const RingBuffer* rb) {
    return rb->head == rb->tail;
}

static inline void rb_push(RingBuffer* rb, uint8_t byte) {
    uint16_t next = (rb->head + 1) % UART_RX_BUFFER_SIZE;
    if (next != rb->tail) {
        rb->buf[rb->head] = byte;
        rb->head = next;
    }
}

static inline bool rb_pop(RingBuffer* rb, uint8_t* out) {
    if (rb_is_empty(rb)) return false;
    *out = rb->buf[rb->tail];
    rb->tail = (rb->tail + 1) % UART_RX_BUFFER_SIZE;
    return true;
}

// ===================== Callbacks =====================
static uart_accept_peer_cb_t   accept_peer_cb = nullptr;
static uart_foreign_frame_cb_t foreign_cb     = nullptr;
static uart_command_cb_t       command_cb     = nullptr;

void uart_protocol_set_accept_peer_callback(uart_accept_peer_cb_t cb) {
    accept_peer_cb = cb;
}

void uart_protocol_set_foreign_callback(uart_foreign_frame_cb_t cb) {
    foreign_cb = cb;
}

void uart_protocol_set_command_callback(uart_command_cb_t cb) {
    command_cb = cb;
}

// ===================== Máquina de estados =====================
// Formato: <from>,<service>,<pid>,<value>,#
// O ',#' final é trailer: o '#' fecha o frame; a vírgula anterior é opcional.
// O <value> pode conter vírgulas internas (ex.: listas em Service 5).

typedef enum {
    ST_WAIT_FIELD_START,
    ST_COLLECT_FROM,
    ST_COLLECT_SERVICE,
    ST_COLLECT_PID,
    ST_COLLECT_VALUE,
    ST_COLLECT_VALUE_TRAILER,
    ST_FRAME_COMPLETE
} ParseState;

static ParseState state = ST_WAIT_FIELD_START;
static char       field_buf[UART_MAX_FRAME_LEN];
static uint8_t    field_idx   = 0;
static uint8_t    field_count = 0;

static uint8_t  frame_from    = 0;
static uint8_t  frame_service = 0;
static uint16_t frame_pid     = 0;
static char     frame_value[UART_MAX_FRAME_LEN];

static void reset_frame(void) {
    state = ST_WAIT_FIELD_START;
    field_idx = 0;
    field_count = 0;
    frame_from = 0;
    frame_service = 0;
    frame_pid = 0;
    frame_value[0] = '\0';
}

// Finaliza o frame (4 campos obrigatórios) e despacha.
static void commit_frame(void) {
    // Serial.println("commit_frame");
    if (field_count != 4) {
        reset_frame();
        return;
    }
    // Serial.println("commit_frame 2");
    bool accept_local = true;
        // (frame_from == GH_LOCAL_ID) ||
        // (frame_from == GH_BROADCAST_ID) ||
        // (accept_peer_cb && accept_peer_cb(frame_from));
    // Serial.printf("[proto] from=%u svc=%u pid=%u val='%s'\n",
            //   frame_from, frame_service, frame_pid, frame_value);
    if (accept_local) {
        // 1) Atualiza a fonte da verdade local.
        gh.setValueByServicePID(frame_service, frame_pid, frame_value);

        // 2) Dispara efeitos colaterais (STM32: aciona hardware).
        if (command_cb) {
            command_cb(frame_service, frame_pid, frame_value);
        }
    } else if (foreign_cb) {
        // Frame de outra estufa: encaminha ao roteador.
        foreign_cb(frame_from, frame_service, frame_pid, frame_value);
    }

    reset_frame();
}

static void parse_byte(uint8_t byte) {
    // Serial.println("parse_byte");
    char c = (char)byte;

    switch (state) {
    case ST_WAIT_FIELD_START:
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') return;
        if (c == ',') return;
        if (c == '#') { reset_frame(); return; }
        field_idx = 0;
        field_buf[field_idx++] = c;
        state = ST_COLLECT_FROM;
        break;

    case ST_COLLECT_FROM:
        if (c == ',') {
            field_buf[field_idx] = '\0';
            frame_from = (uint8_t)atoi(field_buf);
            field_idx = 0; field_count = 1;
            state = ST_COLLECT_SERVICE;
        } else if (c == '#') {
            reset_frame();
        } else {
            if (field_idx < UART_MAX_FRAME_LEN - 1)
                field_buf[field_idx++] = c;
        }
        break;

    case ST_COLLECT_SERVICE:
        if (c == ',') {
            field_buf[field_idx] = '\0';
            frame_service = (uint8_t)atoi(field_buf);
            field_idx = 0; field_count = 2;
            state = ST_COLLECT_PID;
        } else if (c == '#') {
            reset_frame();
        } else {
            if (field_idx < UART_MAX_FRAME_LEN - 1)
                field_buf[field_idx++] = c;
        }
        break;

    case ST_COLLECT_PID:
        if (c == ',') {
            field_buf[field_idx] = '\0';
            frame_pid = (uint16_t)atoi(field_buf);
            field_idx = 0; field_count = 3;
            state = ST_COLLECT_VALUE;
        } else if (c == '#') {
            reset_frame();
        } else {
            if (field_idx < UART_MAX_FRAME_LEN - 1)
                field_buf[field_idx++] = c;
        }
        break;

    case ST_COLLECT_VALUE:
        if (c == '#') {
            field_buf[field_idx] = '\0';
            strncpy(frame_value, field_buf, UART_MAX_FRAME_LEN - 1);
            frame_value[UART_MAX_FRAME_LEN - 1] = '\0';
            field_count = 4;
            state = ST_FRAME_COMPLETE;
        } else if (c == ',') {
            state = ST_COLLECT_VALUE_TRAILER;
        } else {
            if (field_idx < UART_MAX_FRAME_LEN - 1)
                field_buf[field_idx++] = c;
        }
        break;

    case ST_COLLECT_VALUE_TRAILER:
        if (c == '#') {
            field_buf[field_idx] = '\0';
            strncpy(frame_value, field_buf, UART_MAX_FRAME_LEN - 1);
            frame_value[UART_MAX_FRAME_LEN - 1] = '\0';
            field_count = 4;
            state = ST_FRAME_COMPLETE;
        } else {
            // Vírgula faz parte do value.
            if (field_idx < UART_MAX_FRAME_LEN - 1)
                field_buf[field_idx++] = ',';
            if (field_idx < UART_MAX_FRAME_LEN - 1)
                field_buf[field_idx++] = c;
            state = ST_COLLECT_VALUE;
        }
        break;

    case ST_FRAME_COMPLETE:
        reset_frame();
        break;
    }
}

// ===================== Interface pública =====================
void uart_protocol_init(void) {
    Serial.println("uart_protocol_init");
    rx_ring.head = rx_ring.tail = 0;
    tx_ring.head = tx_ring.tail = 0;
    reset_frame();
    uart_hal_init();
}

void uart_protocol_poll(void) {
    // Serial.println("uart_protocol_poll");
    uart_hal_rx_pump();   // NOVO: puxa bytes do HardwareSerial

    uint8_t byte;
    while (rb_pop(&rx_ring, &byte)) {
        parse_byte(byte);
        if (state == ST_FRAME_COMPLETE) {
            commit_frame();
        }
    }
}

bool uart_send_value(uint8_t from, uint8_t service, uint16_t pid,
                     const char* value_str) {
    Serial.println("uart_send_value");
    char frame[UART_MAX_FRAME_LEN];
    int len = snprintf(frame, sizeof(frame), "%u,%u,%u,%s,#",
                       (unsigned)from, (unsigned)service,
                       (unsigned)pid, value_str ? value_str : "");
    if (len <= 0 || len >= (int)sizeof(frame)) return false;

    uint16_t free_space =
        (tx_ring.tail - tx_ring.head - 1 + UART_TX_BUFFER_SIZE)
        % UART_TX_BUFFER_SIZE;
    if ((uint16_t)len > free_space) return false;

    for (int i = 0; i < len; i++) {
        rb_push(&tx_ring, (uint8_t)frame[i]);
    }

    uart_hal_tx_kick();
    return true;
}

bool uart_send_local(uint8_t service, uint16_t pid, const char* value_str) {
    return uart_send_value(GH_LOCAL_ID, service, pid, value_str);
}

void uart_protocol_rx_byte_isr(uint8_t byte) {
    rb_push(&rx_ring, byte);
    //  Serial.println("uart_protocol_rx_byte_isr");
}

int uart_protocol_tx_next_byte_isr(void) {
    uint8_t byte;
    if (!rb_pop(&tx_ring, &byte)) return -1;
    return (int)byte;
}