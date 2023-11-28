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

typedef struct {
	unsigned int head;
	unsigned int length;
	unsigned int size;
	unsigned char *array;
}RingQueue;

void print_ring_queue(RingQueue *rq);
int ring_queue_init(RingQueue * rq, uint8_t array[], uint32_t size);
int ring_queue_write(RingQueue * rq, uint8_t buff[], uint32_t len);
int ring_queue_read(RingQueue * rq, uint8_t flag[], uint32_t flag_len, uint8_t data[], uint32_t data_len);
void ring_queue_clear(RingQueue * rq);
void ring_queue_test();

unsigned short do_crc(unsigned char *ptr, int len);

#endif /* UTIL_H_ */
