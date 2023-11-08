/*
 * enc_oid.c
 *
 *  Created on: 2023年2月10日
 *      Author: wangyanyu
 */

#include <enc-oid.h>
#include "sdk_project_config.h"
#include "math.h"
#include "assert.h"
#include "util.h"
#include "errcode.h"
#include "can-mailbox.h"
#include "uart.h"



const uint32_t ENC_OID_TIMEOUT_MS = ENC_OID_DEV_TIMEOUT; // online time in ms
const uint32_t ENC_OID_CAN_TIMEOUT_MS = ENC_OID_CAN_TIMEOUT;

EncOID ENCOID[ENC_CNT];
const char OIDNAME[] = "OID Enc";

static void check_enc()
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

Result_t enc_oid_init()
{
	for(size_t i = 0; i < ENC_CNT; i++) {
		ENCOID[i].addr = i + 1; // TODO: 改地址
		ENCOID[i].online = 0;
		ENCOID[i].degree = 0.0;
	}

	return SUCCESS;
}

void enc_oid_start()
{
	uint8_t data[4] = {0x04, 0x01, 0x05, 0x40, 0xaa};
    uint32_t msg_id = 0x01;
    flexcan_data_info_t dataInfo =
    {
            .data_length = ENC_OID_CAN_CLEAR_FRMAE_LENGTH,
            .msg_id_type = FLEXCAN_MSG_ID_EXT,
    };

    /* Configure TX message buffer with index TX_MSG_ID and TX_MAILBOX*/
    FLEXCAN_DRV_ConfigTxMb(ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX, &dataInfo, msg_id);
    /* Execute send non-blocking */
    FLEXCAN_DRV_SendBlocking(ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX, &dataInfo, msg_id, data, ENC_OID_CAN_TIMEOUT);

}

void encoder_oid_can_callback( flexcan_msgbuff_t *msg )
{
//	u1_printf("on enc oid can recv callback\n");
//	u1_printf("cs: 0x%x id: 0x%x len: %d data: [", msg->cs, msg->id, msg->length);
//	for(size_t i = 0; i < msg->length; i++) {
//		u1_printf("0x%x ",msg->data[i]);
//	}
//	u1_printf("]\r\n");
	float tmp = 0.0;
	EncOID * instance;

	// 解析角度
	uint8_t *data = msg->data;
	if (msg->dataLen >= 6){
		tmp = 360. * (((data[6] << 24) + (data[5] << 16) + (data[4] << 8) + data[3]) - 4096 * 49.5) / (
                4096. * REDUCTION_RATIO);
		tmp = ( (float)( (int)( tmp*100 ) ) )/100;
	} else {
		u1_printf("oid can recv handled length < 6");
		return;
	}

	// 查找地址
	unsigned int ret = 0;
	uint32_t id = msg->msgId - ENC_OID_DEGREE_CAN_BASE;
	for(size_t i = 0; i < ENC_CNT; i++) {
		instance = &ENCOID[i];
		if(instance->addr == id){
		    instance->tick_overflow = (instance->tick_cnt > OSIF_GetMilliseconds() + ENC_OID_DEV_TIMEOUT) ? (1) : (0);
		    instance->tick_cnt = OSIF_GetMilliseconds() + ENC_OID_DEV_TIMEOUT;
			instance->degree = tmp;
			return;
		}
	}
	// 没找到变量地址
	u1_printf("not fined id . cs: 0x%lx id: 0x%lx len: %d data: [", msg->cs, msg->dataLen, msg->dataLen);
	for(size_t i = 0; i < msg->dataLen; i++) {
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

	uint8_t clear_data[4] = {0x0c, 0x01, 0x00, 0x00};
    flexcan_data_info_t dataInfo =
    {
            .data_length = ENC_OID_CAN_CLEAR_FRMAE_LENGTH,
            .msg_id_type = FLEXCAN_MSG_ID_EXT,
    };
    uint32_t msg_id = ENCOID[id].addr + ENC_OID_DEGREE_CAN_BASE;

    /* Configure TX message buffer with index TX_MSG_ID and TX_MAILBOX*/
    FLEXCAN_DRV_ConfigTxMb(ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX, &dataInfo, msg_id);

    /* Execute send non-blocking */
    FLEXCAN_DRV_SendBlocking(ENC_OID_CAN_INS, ENC_OID_CAN_SEND_MAILBOX, &dataInfo, msg_id, clear_data, ENC_OID_CAN_TIMEOUT);
	return status;
}
void enc_oid_update()
{
	EncOID * instance;
	for(size_t i = 0; i < ENC_CNT; i++) {
		instance = &ENCOID[i];
	    if(instance->tick_overflow != 0) {
	    	instance->online = (instance->tick_cnt + ENC_OID_DEV_TIMEOUT >= OSIF_GetMilliseconds() + ENC_OID_DEV_TIMEOUT) ? (true) : (false);
	    } else {
	    	instance->online = (instance->tick_cnt >= OSIF_GetMilliseconds()) ? (true) : (false);
	    }
	}
}
//void OidTimerCallback( TimerHandle_t xTimer )
//{
////	(void)xTimer;
//// 	u1_printf("on enc oid timer, start enc oid \n");
//	void * id = pvTimerGetTimerID(xTimer);
////	enc_oid_start();
//	for(size_t i = 0; i < ENC_CNT; i++) {
//		if(id == (void *)&ENCOID[i].timer_id) {
//			ENCOID[i].online = 0;
////			u1_printf(" enc oid can callback cnt %d \r\n", ENCOID[i].can_callback_cnt);
//			ENCOID[i].can_callback_cnt = 0;
//		}
//	}
//}

