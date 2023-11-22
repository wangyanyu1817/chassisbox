/*
 * uart.h
 *
 *  Created on: 2020Äê11ÔÂ18ÈÕ
 *      Author: Administrator
 */

#ifndef UART_H_
#define UART_H_

#include <stdio.h>
#include <stdbool.h>
#include "errcode.h"

#define LOG_OUTPUT_UART (1U)
#define LOG_OUTPUT_CAN (2)
#define LOG_OUTPUT (LOG_OUTPUT_CAN)

#if (LOG_OUTPUT == LOG_OUTPUT_CAN)

#define LOG_CAN_MSG_ID (0x10U)
#define REMOTER_LOG_CAN_INS (INST_FLEXCAN_CONFIG_3)
#define log_printf (can2_printf)

#else

#define log_printf (u1_printf)

#endif

Result_t u1_init();
void u1_printf(char* fmt,...);
void can2_printf(char *fmt,...);
void log_print_float(float value);


#endif /* UART_H_ */
