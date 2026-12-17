#ifndef EEZ_VARS_H
#define EEZ_VARS_H

#include <Arduino.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "ui/screens.h"
#include "greenhouse_instance.h"
#include "uart_protocol.h"
#include "ui/vars.h"
#include "ui/ui.h"   
#include "display.h"



#ifdef __cplusplus
extern "C" {
#endif

void eez_vars_init();
void update_ui_variables();

#ifdef __cplusplus
}
#endif

#endif // EEZ_VARS_H