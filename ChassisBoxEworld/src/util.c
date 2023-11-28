
#include <clock.h>
#include <stdbool.h>
#include <stdint.h>
#include <assert.h>
#include <log.h>
#include "sdk_project_config.h"

#include "errcode.h"
#include "util.h"

void dev_online_update(Dev_Online *ins, uint32_t timeout)
{
	assert(ins != NULL);
    ins->tick_overflow = (ins->tick_cnt > OSIF_GetMilliseconds() + timeout) ? (1) : (0);
	ins->tick_cnt = OSIF_GetMilliseconds() + timeout;
}

// check online, device is online return true otherwise return false.
uint8_t dev_online_check(Dev_Online *ins, uint32_t timeout)
{
	assert(ins != NULL);
    if(ins->tick_overflow != 0) {
    	ins->online = (ins->tick_cnt + timeout >= OSIF_GetMilliseconds() + timeout) ? (true) : (false);
    } else {
    	ins->online = (ins->tick_cnt >= OSIF_GetMilliseconds()) ? (true) : (false);
    }
    return ins->online;
}

int ring_queue_init(RingQueue * rq, uint8_t array[], uint32_t size)
{
	assert(rq != NULL);
	assert(array != NULL);
//	if(array != NULL) {
//		return 0;
//	} else {
//		return -1;
//	}
	rq->array = array;
	rq->size = size;
}
void print_ring_queue(RingQueue *rq)
{
	log_printf("show ring queue. head = %d, length = %d, size = %d\r\n",
			rq->head,
			rq->length,
			rq->size
			);
	log_printf("array = [ ");
	for(uint32_t i = 0; i < rq->size; i++){
		log_printf("0x%x ", rq->array[i]);
		if(i > 0 && i % 5 == 0)
			log_printf("\r\n");
	}
	log_printf("]\r\n");
}
int ring_queue_write(RingQueue * rq, uint8_t buff[], uint32_t len)
{
	uint32_t write_id;
	uint32_t temp_write_len;
	uint8_t *data;
	uint8_t flow = false;
	assert(rq != NULL);
	assert(rq->array != NULL);
	assert(buff != NULL);

	if(len >= rq->size ) {
		return -1;
	}
	write_id = (rq->head + rq->length) % rq->size;
	if((write_id + len) >= rq->size) {
		temp_write_len = rq->size - write_id;
		memcpy(&(rq->array[write_id]), buff, temp_write_len);
		memcpy(rq->array, buff + temp_write_len, len - temp_write_len);
	} else {
		memcpy(&(rq->array[write_id]), buff, len);
	}
	// handle overflow
	if(rq->length > 0) {
		if(\
			(write_id <= rq->head && write_id + len > rq->head) \
		||  (\
				(write_id > rq->head)\
				&& (write_id < ((write_id + len) % rq->head))\
				&& (((write_id + len) % rq->size) >= rq->head)\
			)\
		) {
			rq->head = (write_id + len) % rq->size;
		}
	}

	rq->length += len;
	if(rq->length > rq->size) {
		rq->length = rq->size;
	}
}
static inline void ring_queue_head_update(RingQueue * rq)
{
	rq->head = (rq->head + rq->length) % rq->size;
}
int ring_queue_read(RingQueue * rq, uint8_t flag[], uint32_t flag_len, uint8_t data[], uint32_t data_len)
{
	uint32_t temp_id, temp_find_id;
	bool find_flag = true;
	uint8_t i;

	assert(rq != NULL);
	assert(flag != NULL);
	assert(data != NULL);
	assert(flag_len <= data_len);
	if (rq->length < data_len) {
		return -1;
	}
//	if(rq->length == data_len) { // queue just have one frame data
//		for(i = 0; i < flag_len; i++) {
//			temp_id = (rq->head + i) % rq->size;
//			if(rq->array[temp_id] != flag[i]) {
//				find_flag = false;
//				break;
//			}
//		}
//
//		if(find_flag == true) {
//			memcpy(data, &(rq->array[rq->head]), rq->length);
//			rq->head = (rq->head + rq->length) % rq->size;
//			return rq->length;
//		}
//		return 0;
//	}

	for(i = 0; i < rq->length; i++) {
		temp_id = (rq->head + i) % rq->size;
		if(rq->array[temp_id] == flag[0]) {
			for(uint8_t j = 0; j < flag_len; j++) {
				temp_find_id = (temp_id + j) % rq->size;
				if(rq->array[temp_find_id] != flag[j]) {
					find_flag = false;
					break;
				}
			}
			if(find_flag == true) {
				rq->length -= i;
				rq->head = temp_id;

				if((rq->head + data_len) > rq->size) {
					memcpy(data, &(rq->array[rq->head]), (rq->size - rq->head));
					memcpy(data + (rq->size - rq->head), rq->array, data_len - (rq->size - rq->head));
				} else {
					memcpy(data, &(rq->array[rq->head]), data_len);
				}
				rq->length -= data_len;
				rq->head = (rq->head + data_len) % rq->size;
				return data_len;
			}
		}
	}
	return 0;

}
void ring_queue_test()
{
	uint8_t test_buff[10] = {0};
	uint8_t test_write_buff[8] = {1, 2, 3, 4, 5, 6, 7, 8};
	uint8_t test_read_buff[8] = {0};
	uint8_t flag[2] = {1, 2,};
	uint8_t flag_len = 2;
	RingQueue rq = {
			0,
			0,
			10,
			test_buff,
//			{
//				0,0,0,0,0,
//				0,0,0,0,0
//			},
	};
	ring_queue_init(&rq, test_read_buff, 8);

	ring_queue_write(&rq, test_write_buff, 8);
	ring_queue_write(&rq, test_write_buff, 8);
	ring_queue_read(&rq, flag, flag_len, test_read_buff, 8);
	ring_queue_read(&rq, flag, flag_len, test_read_buff, 8);
	ring_queue_write(&rq, test_write_buff, 8);
	ring_queue_read(&rq, flag, flag_len, test_read_buff, 8);
}
void ring_queue_clear(RingQueue * rq)
{
	assert(rq != NULL);
	rq->head = 0;
	rq->length = 0;
}

//直接计算法计算crc
unsigned short do_crc(unsigned char *ptr, int len)
{
    unsigned int i;
    unsigned short crc = 0xFFFF;

    while(len--)
    {
        crc ^= *ptr++;
        for (i = 0; i < 8; ++i)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xA001;
            else
                crc = (crc >> 1);
        }
    }

    return crc;
}
