/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#include <Arduino.h>

#ifndef __service_09_SER_H__
#define __service_09_SER_H__
#include <Arduino.h>
#include "tools.h"
#include "display.h"
#include "comm_bt.h"

void on_service_09_ser(String line_in);
void com_0x09_0x09(String line_in);
void com_0x09_0x03(String line_in);
void com_0x09_0x02(String line_in);
void setup_rtc(String msg);

extern uint32_t subSec;
extern byte seconds;
extern byte minutes;
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;

extern String dateTimeActual ;

extern String retMsg5[5];
extern String retMsg10[10];

#endif 