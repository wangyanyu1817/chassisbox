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

Result_t u1_init();
void u1_printf(char* fmt,...);
void PrintFloat(float value);
unsigned short do_crc(unsigned char *ptr, int len);

#endif /* UART_H_ */
