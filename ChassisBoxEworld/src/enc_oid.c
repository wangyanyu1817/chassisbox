/*
 * enc_oid.c
 *
 *  Created on: 2023年2月10日
 *      Author: wangyanyu
 */

#include "FreeRTOS.h"
#include "math.h"
#include "assert.h"
#include "util.h"
#include "errcode.h"
#include "canbus.h"
#include "canrecv.h"
#include "uart.h"
#include "event_groups.h"
#include "enc_oid.h"

void OidCanFrameCallback( can_message_t *msg );
void OidTimerCallback( TimerHandle_t xTimer );

EventGroupHandle_t ENCOIDEVENTS;
void check_enc()
{
	float enc_degre[ENC_CNT] = {0.0};
	uint8_t enc_data[ENC_CNT] = {0};

	enc_oid_get_online(enc_data, ENC_CNT);
	u1_printf(" enc online: ");
	for(size_t i = 0; i < ENC_CNT; i++) {
		u1_printf("%d ", enc_data[i]);
	}

	enc_oid_get_degree(enc_degre, ENC_CNT);
	u1_printf("enc degree: ");
	for(size_t i = 0; i < ENC_CNT; i++) {
		u1_printfloat(enc_degre[i]);
//		u1_printf("%f ", enc_degre[i]);
		u1_printf(" ");
	}

	u1_printf("\n");
}
//TODO: 定时时间错误
//const TickType_t ENC_OID_TIME_TICK = ENC_OID_DEV_TIMEOUT; // 掉线时间
TickType_t ENC_OID_TIMEOUT_MS; // 掉线时间

//TickType_t TIMER_UNIQUE_ID = 0; // 定时器id，需要和其他定时间不相同
TickType_t ENC_OID_CAN_SEND_BLOCK_TIMEOUT;
//const TickType_t ENC_OID_Frequency = pdMS_TO_TICKS(ENC_OID_CAN_TIMEOUT); // 掉线时间
EncOID ENCOID[ENC_CNT];
const char OIDNAME[] = "OID Enc";


Result_t enc_oid_init()
{
	ENC_OID_TIMEOUT_MS = pdMS_TO_TICKS(ENC_OID_DEV_TIMEOUT);
	ENC_OID_CAN_SEND_BLOCK_TIMEOUT = pdMS_TO_TICKS(ENC_OID_CAN_TIMEOUT);
	for(size_t i = 0; i < ENC_CNT; i++) {
		ENCOID[i].addr = i + 1; // TODO: 改地址
		ENCOID[i].online = 0;
		ENCOID[i].degree = 0.0;
		ENCOID[i].can_callback_cnt = 0;

		ENCOID[i].timer_id = get_timer_unique_id();
		ENCOID[i].timer = xTimerCreate(
										"example timer", // Just a text name, not used by the kernel.
										ENC_OID_TIMEOUT_MS,      // The timer period in ticks.
										pdTRUE,			 // The timers will auto-reload themselves when they expire.
										&ENCOID[i].timer_id, // Assign each timer a unique id equal to its array index.
										OidTimerCallback	 // Each timer calls the same callback when it expires.
										);
		if(ENCOID[i].timer == NULL) {
			u1_printf("%s %d create timer failed\n",OIDNAME,i);
			return ENC_INIT_FAILED_CODE;
		} else {
			if( xTimerStart(ENCOID[i].timer, 0 ) != pdPASS ) {
				u1_printf("%s %d start timer failed\n",OIDNAME,i);
				return ENC_INIT_FAILED_CODE;
			}
		}
		Result_t ret = ENC_OID_CAN_SUBSCRIBE(ENCOID[i].addr + ENC_OID_DEGREE_CAN_BASE, OidCanFrameCallback);
		if(ret != SUCCESS) {
			u1_printf("subscribe 0x01 failed, %d", ret);
		}
	}

	return SUCCESS;
}

void enc_oid_start()
{

	can_message_t Tx_msg3 = {
				 .cs = 0,
				 .id = 0x01,
				 .data[0] = 0x04,
				 .data[1] = 0x01,
				 .data[2] = 0x05,
				 .data[3] = 0x40,
				 .data[4] = 0xaa,
//				 .data[5] = 0x5,
//				 .data[6] = 0x6,
//				 .data[7] = 0x7,
				 .length = 4
	 };
// 这里不能阻塞，还没有进子任务
//	status_t r = CAN_Send(&ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX, &Tx_msg2);
//	if(r != STATUS_SUCCESS) {
//		u1_printf("ENC OID START CAN SEND FAILED %d",r);
//	}
//	status_t s = CAN_GetTransferStatus(&ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX);
//	while(s == STATUS_BUSY) {
//		s = CAN_GetTransferStatus(&ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX);
//	} // 等待发送完成
	status_t r = CAN_Send(&ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX, &Tx_msg3);
	if(r != STATUS_SUCCESS) {
		u1_printf("ENC OID START CAN SEND FAILED %d",r);
	}
//	while(CAN_GetTransferStatus(&ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX) == STATUS_BUSY); // 等待发送完成

}
void OidCanFrameCallback( can_message_t *msg )
{
//	u1_printf("on enc oid can recv callback\n");
//	u1_printf("cs: 0x%x id: 0x%x len: %d data: [", msg->cs, msg->id, msg->length);
//	for(size_t i = 0; i < msg->length; i++) {
//		u1_printf("0x%x ",msg->data[i]);
//	}
//	u1_printf("]\r\n");
	float tmp = 0.0;

	// 解析角度
	uint8_t *data = msg->data;
	if (msg->length >= 6){
		tmp = 360. * (((data[6] << 24) + (data[5] << 16) + (data[4] << 8) + data[3]) - 4096 * 49.5) / (
                4096. * REDUCTION_RATIO);
		tmp = ( (float)( (int)( tmp*100 ) ) )/100;
	} else {
		u1_printf("oid can recv handled length < 6");
		return;
	}

	// 查找地址
	unsigned int ret = 0;
	uint32_t id = msg->id - ENC_OID_DEGREE_CAN_BASE;
	for(size_t i = 0; i < ENC_CNT; i++) {
		if(ENCOID[i].addr == id){
			ENCOID[i].degree = tmp;
			ENCOID[i].online = 1;
			ret = xTimerReset(ENCOID[i].timer, 10);
			if(ret != pdPASS) {
				u1_printf("enc oid reset timer failed  0x%x\n", ret);
			}
			ENCOID[i].can_callback_cnt++;
			return;
		}
	}
	// 没找到变量地址
	u1_printf("not fined id . cs: 0x%lx id: 0x%lx len: %d data: [", msg->cs, msg->id, msg->length);
	for(size_t i = 0; i < msg->length; i++) {
		u1_printf("0x%x ",msg->data[i]);
	};
	u1_printf("]");
	u1_printf("show all node: [ ");
	for(size_t i = 0; i < ENC_CNT; i++) {
		u1_printf("0x%x ", ENCOID[i].addr);
	}
	u1_printf("]");
}
void enc_oid_get_degree(float buf[], size_t len)
{
	assert(len >= ENC_CNT);
	assert(buf != NULL);
	for(size_t i = 0; i < ENC_CNT; i++) {
		buf[i] = ENCOID[i].degree;
	}
}
void enc_oid_get_online(uint8_t buf[], size_t len)
{
	assert(len >= ENC_CNT);
	assert(buf != NULL);
	for(size_t i = 0; i < ENC_CNT; i++) {
		buf[i] = ENCOID[i].online;
	}
}
uint8_t  enc_oid_is_online()
{
	uint8_t cnt = 0;
	for(size_t i = 0; i < ENC_CNT; i++) {
		cnt += ENCOID[i].online;
	}
	return cnt == ENC_CNT ? 1 : 0;
}


Result_t enc_oid_clear_zero(size_t id)
{
	status_t status;
	can_message_t Tx_msg1 = {
				 .cs = 0x00,
				 .id = ENCOID[id].addr + ENC_OID_DEGREE_CAN_BASE,
				 .data[0] = 0x04,
				 .data[1] = ENCOID[id].addr + ENC_OID_DEGREE_CAN_BASE,
				 .data[2] = 0x0c,
				 .data[3] = 0x01,
				 .data[4] = 0x00,
				 .data[5] = 0x00,
				 .data[6] = 0x00,
				 .data[7] = 0x00,
				 .length = 4
	};
	status = CAN_SendBlocking(&ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX, &Tx_msg1,ENC_OID_CAN_SEND_BLOCK_TIMEOUT);
	return status;
}
void OidTimerCallback( TimerHandle_t xTimer )
{
//	(void)xTimer;
// 	u1_printf("on enc oid timer, start enc oid \n");
	void * id = pvTimerGetTimerID(xTimer);
//	enc_oid_start();
	for(size_t i = 0; i < ENC_CNT; i++) {
		if(id == (void *)&ENCOID[i].timer_id) {
			ENCOID[i].online = 0;
//			u1_printf(" enc oid can callback cnt %d \r\n", ENCOID[i].can_callback_cnt);
			ENCOID[i].can_callback_cnt = 0;
		}
	}
}

