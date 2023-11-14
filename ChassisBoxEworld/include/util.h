/*
 * delay.h
 *
 *  Created on: 2020Äê11ÔÂ18ÈÕ
 *      Author: Administrator
 */

#ifndef UTIL_H_
#define UTIL_H_

#include <stdint.h>

//#define MAX_CAN_NODE 0x80
//
//typedef uint16_t CanId;

typedef int32_t Speed;

#if 0
void delay_ms(uint32_t nms);
void delay_us(uint32_t nus);
int delay_init(void);
#endif
//uint8_t get_timer_unique_id();

//device online update and check interface function, base osif_baremetal

typedef struct {
	uint8_t online;
	uint32_t tick_cnt;
	uint8_t tick_overflow;
}Dev_Online;

void dev_online_update(Dev_Online *ins, uint32_t timeout);
// check online, device is online return true otherwise return false.
uint8_t dev_online_check(Dev_Online *ins, uint32_t timeout);

unsigned short do_crc(unsigned char *ptr, int len);

#endif /* UTIL_H_ */
