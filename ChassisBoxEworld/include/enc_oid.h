/*
 * enc_oid.h
 *
 *  Created on: 2023年2月10日
 *      Author: wangyanyu
 */

#ifndef ENC_OID_H_
#define ENC_OID_H_

#include "FreeRTOS.h"
#include "timers.h"
#define ENC_CNT 4UL
#define ENC_OID_DEV_TIMEOUT 200U
#define ENC_OID_CAN_TIMEOUT 100U

#define REDUCTION_RATIO (98. / 15.)  // 减速比

#define ENC_OID_CAN_INS can0_ins
#define ENC_OID_CAN_SUBSCRIBE can0_frame_subscribe
#define ENC_OID_DEGREE_CAN_BASE 0x20
#define ENC_OID_CAN_SEND_MAILBOX	TX_MAILBOX_CAN0

typedef struct {
	float degree;
	uint8_t addr;
	uint8_t online;
	TimerHandle_t timer;
	uint8_t timer_id;
	size_t can_callback_cnt;
//	QueueHandle_t QUEUE;
}EncOID;

extern EncOID ENCOID[];
Result_t enc_oid_init();
void enc_oid_start();
void enc_oid_get_degree(float buf[], size_t len);
void enc_oid_get_online(uint8_t buf[], size_t len);
uint8_t  enc_oid_is_online();
#endif /* ENC_OID_H_ */
