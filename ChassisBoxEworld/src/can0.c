/*
 * canbus
 * 2023/10/25,base free_rtos , can pal is too many space in heap, turn to can0.c can1.c can2.c which call can driver.
*/
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>

#include "status.h"
#include "errcode.h"
#include "uart.h"
#include "sdk_project_config.h"
//#include "projdefs.h"
#include "can0.h"
#include "can-mailbox.h"

#define CAN_INS INST_FLEXCAN_CONFIG_1
#define Rx_Filter  0x0

flexcan_msgbuff_t CAN_MSG[CAN_MAILBOX_CNT];
flexcan_data_info_t CAN_RECV_MB_CONFIG[CAN_MAILBOX_CNT];

uint32_t CAN0_ERROR_CNT;

void can0_event_callback (uint8_t instance, flexcan_event_type_t eventType, uint32_t buffIdx, flexcan_state_t *flexcanState)
{
	(void)flexcanState; //此处防止警报

	switch(eventType) //回调事件
	{
		case FLEXCAN_EVENT_RX_COMPLETE: //接收完成 事件
			if (GREEN_TRAN_CAN_RX_MAILBOX == buffIdx) {
				FLEXCAN_DRV_Receive(instance, buffIdx, &CAN_MSG[0]); //接收报文并重新注册回调函数
				GREEN_TRAN_CAN_RX_CALLBACK(&CAN_MSG[0]);
			}
			else if (CAN_REMOTER_CAN_RX_MAILBOX == buffIdx) {
				FLEXCAN_DRV_Receive(instance, buffIdx, &CAN_MSG[1]); //接收报文并重新注册回调函数
				CAN_REMOTER_CAN_RX_CALLBACK(&CAN_MSG[1]);
			}
			else if (ENC_OID_CAN_RX_MAILBOX == buffIdx) {
				FLEXCAN_DRV_Receive(instance, buffIdx, &CAN_MSG[2]); //接收报文并重新注册回调函数
				ENC_OID_CAN_RX_CALLBACK(&CAN_MSG[2]);
			}
			else if (KEYA_1T1_MOTOR_CAN_RX_MAILBOX == buffIdx) {
				FLEXCAN_DRV_Receive(instance, buffIdx, &CAN_MSG[3]); //接收报文并重新注册回调函数
				KEYA_1T1_MOTOR_CAN_RX_CALLBACK(&CAN_MSG[3]);
			}
			break;
		case FLEXCAN_EVENT_TX_COMPLETE: //发送完成事件
//			if (GREEN_TRAN_CAN_TX_MAILBOX == buffIdx) {
//				FLEXCAN_DRV_Receive(instance, buffIdx, &CAN_MSG[0]); //接收报文并重新注册回调函数
//			}
//			else if (CAN_REMOTER_CAN_TX_MAILBOX == buffIdx) {
//				FLEXCAN_DRV_Receive(instance, buffIdx, &CAN_MSG[1]); //接收报文并重新注册回调函数
//			}
			break;
		default:
			break;
	}
}
void can0_error_callback(uint8_t instance, flexcan_event_type_t eventType, flexcan_state_t *flexcanState)
{
	CAN0_ERROR_CNT++;
}

void can0_send(uint32_t mailbox, uint32_t messageId, uint8_t * data, uint32_t len)
{
    /* Set information about the data to be sent
     *  - 1 byte in length
     *  - Standard message ID
     *  - Bit rate switch enabled to use a different bitrate for the data segment
     *  - Flexible data rate enabled
     *  - Use zeros for FD padding
     */
    flexcan_data_info_t dataInfo =
    {
            .data_length = len,
            .msg_id_type = FLEXCAN_MSG_ID_EXT,
    };

    /* Configure TX message buffer with index TX_MSG_ID and TX_MAILBOX*/
    FLEXCAN_DRV_ConfigTxMb(CAN_INS, mailbox, &dataInfo, messageId);

    /* Execute send non-blocking */
    FLEXCAN_DRV_Send(CAN_INS, mailbox, &dataInfo, messageId, data);

}
void can0_sendblocking(uint32_t mailbox, uint32_t messageId, uint8_t * data, uint32_t len, uint32_t timeout_ms)
{
    /* Set information about the data to be sent
     *  - 1 byte in length
     *  - Standard message ID
     */
    flexcan_data_info_t dataInfo =
    {
            .data_length = len,
            .msg_id_type = FLEXCAN_MSG_ID_STD,
    };

    /* Configure TX message buffer with index TX_MSG_ID and TX_MAILBOX*/
    FLEXCAN_DRV_ConfigTxMb(CAN_INS, mailbox, &dataInfo, messageId);

    /* Execute send blocking */
    FLEXCAN_DRV_SendBlocking(CAN_INS, mailbox, &dataInfo, messageId, data, timeout_ms); // ms
}
void can0_init()
{
	status_t status;
	flexcan_data_info_t * datainfo;

	FLEXCAN_DRV_Init(CAN_INS, &flexcanState0, &flexcanInitConfig0);

    FLEXCAN_DRV_InstallEventCallback(CAN_INS, can0_event_callback, NULL);
    FLEXCAN_DRV_InstallErrorCallback(CAN_INS, can0_error_callback, NULL);

    FLEXCAN_DRV_SetRxMaskType(CAN_INS, FLEXCAN_RX_MASK_INDIVIDUAL);

//  green tran motor CAN init
    datainfo = &CAN_RECV_MB_CONFIG[0];
    datainfo->data_length = GREEN_TRAN_CAN_RX_LENGTH;
    datainfo->msg_id_type = GREEN_TRAN_CAN_RX_TYPE;
    status = FLEXCAN_DRV_ConfigRxMb(CAN_INS, GREEN_TRAN_CAN_RX_MAILBOX, datainfo, Rx_Filter);
    DEV_ASSERT(status == STATUS_SUCCESS);
    status = FLEXCAN_DRV_SetRxIndividualMask(CAN_INS, GREEN_TRAN_CAN_RX_TYPE, GREEN_TRAN_CAN_RX_MAILBOX, GREEN_TRAN_CAN_RX_MASK);
    DEV_ASSERT(status == STATUS_SUCCESS);
    status = FLEXCAN_DRV_Receive(CAN_INS, GREEN_TRAN_CAN_RX_MAILBOX, &CAN_MSG[0]);
    DEV_ASSERT(status == STATUS_SUCCESS);

//  remoter CAN init
	datainfo = &CAN_RECV_MB_CONFIG[1];
	datainfo->data_length = CAN_REMOTER_CAN_RX_LENGTH;
	datainfo->msg_id_type = CAN_REMOTER_CAN_RX_TYPE;
	status = FLEXCAN_DRV_ConfigRxMb(CAN_INS, CAN_REMOTER_CAN_RX_MAILBOX, datainfo, 0x02); // 对端can id
	DEV_ASSERT(status == STATUS_SUCCESS);
//	status = FLEXCAN_DRV_SetRxIndividualMask(CAN_INS, CAN_REMOTER_CAN_RX_TYPE, CAN_REMOTER_CAN_RX_MAILBOX, CAN_REMOTER_CAN_RX_MASK);
//	DEV_ASSERT(status == STATUS_SUCCESS);
	status = FLEXCAN_DRV_Receive(CAN_INS, CAN_REMOTER_CAN_RX_MAILBOX, &CAN_MSG[1]);
	DEV_ASSERT(status == STATUS_SUCCESS);

//  oid encoder CAN init
	datainfo = &CAN_RECV_MB_CONFIG[2];
	datainfo->data_length = ENC_OID_CAN_RX_LENGTH;
	datainfo->msg_id_type = ENC_OID_CAN_RX_TYPE;
	status = FLEXCAN_DRV_ConfigRxMb(CAN_INS, ENC_OID_CAN_RX_MAILBOX, datainfo, Rx_Filter);
	DEV_ASSERT(status == STATUS_SUCCESS);
	status = FLEXCAN_DRV_SetRxIndividualMask(CAN_INS, ENC_OID_CAN_RX_TYPE, ENC_OID_CAN_RX_MAILBOX, ENC_OID_CAN_RX_MASK);
	DEV_ASSERT(status == STATUS_SUCCESS);
	status = FLEXCAN_DRV_Receive(CAN_INS, ENC_OID_CAN_RX_MAILBOX, &CAN_MSG[0]);
	DEV_ASSERT(status == STATUS_SUCCESS);

//  keya motor CAN init
	datainfo = &CAN_RECV_MB_CONFIG[3];
	datainfo->data_length = KEYA_1T1_MOTOR_CAN_RX_LENGTH;
	datainfo->msg_id_type = KEYA_1T1_MOTOR_CAN_RX_TYPE;
	status = FLEXCAN_DRV_ConfigRxMb(CAN_INS, KEYA_1T1_MOTOR_CAN_RX_MAILBOX, datainfo, Rx_Filter);
	DEV_ASSERT(status == STATUS_SUCCESS);
	status = FLEXCAN_DRV_SetRxIndividualMask(CAN_INS, KEYA_1T1_MOTOR_CAN_RX_TYPE, KEYA_1T1_MOTOR_CAN_RX_MAILBOX, KEYA_1T1_MOTOR_CAN_RX_MASK);
	DEV_ASSERT(status == STATUS_SUCCESS);
	status = FLEXCAN_DRV_Receive(CAN_INS, KEYA_1T1_MOTOR_CAN_RX_MAILBOX, &CAN_MSG[0]);
	DEV_ASSERT(status == STATUS_SUCCESS);
}



