/*
 * canbus 初始化以及接收处理，基于品智科技S32K144开发板
*/
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

//#include "can_pal.h"
#include "status.h"
#include "errcode.h"
#include "uart.h"
#include "sdk_project_config.h"
#include "projdefs.h"
#include"canbus.h"

#define Rx_Filter  0x0

CanRecvItem CanMsgBuff[CANCNT];

QueueHandle_t CanQueue = NULL;

BaseType_t xHigherPriorityTaskWoken = pdFALSE; // can接收中断中优先级任务唤醒标志

QCanMsg QueueCanMsg = {
		.src = Q_SRC_CAN0,
		.item = NULL
};

can_buff_config_t Rx_buffCfg =  {
    .enableFD = false,
    .enableBRS = false,
    .fdPadding = 0U,
    .idType = CAN_MSG_ID_STD,
    .isRemote = false
};
can_buff_config_t Tx_buffCfg =  {
    .enableFD = false,
    .enableBRS = false,
    .fdPadding = 0U,
    .idType = CAN_MSG_ID_STD,
    .isRemote = false
};
// 返回当前消息的指针，以后指针会传到队列中由接收任务处理
can_message_t* CAN0_recvin_msgbuff()
{
	CanRecvItem *msgbuff = &CanMsgBuff[0];
	uint8_t id = msgbuff->cnt;
	assert(id < CANRECVITEMCNT);
	assert(msgbuff != NULL);

	// 按照索引接收数据，存储到全局变量
	can_message_t *msg = &msgbuff->msg[id];
	status_t status = CAN_Receive(&can0_ins, RX_MAILBOX_CAN0, msg); //接收报文并重新注册回调函数
	if(status != STATUS_SUCCESS) {
		u1_printf("can0 receive failed. %d", status);
		return NULL;
	}

	// 更新索引,返回接收到的数据的指针
	msgbuff->cnt = (id + 1) % CANRECVITEMCNT;
	return msg;
}
can_message_t* CAN1_recvin_msgbuff()
{
	CanRecvItem *msgbuff = &CanMsgBuff[1];
	uint8_t id = msgbuff->cnt;
	assert(id < CANRECVITEMCNT);
	assert(msgbuff != NULL);

	// 按照索引接收数据，存储到全局变量
	can_message_t *msg = &msgbuff->msg[id];
	status_t status = CAN_Receive(&can1_ins, RX_MAILBOX_CAN1, msg); //接收报文并重新注册回调函数
	if(status != STATUS_SUCCESS) {
		u1_printf("can1 receive failed. %d", status);
		return NULL;
	}

	// 更新索引,返回接收到的数据的指针
	msgbuff->cnt = (id + 1) % CANRECVITEMCNT;
	return msg;
}
can_message_t* CAN2_recvin_msgbuff()
{
	CanRecvItem *msgbuff = &CanMsgBuff[2];
	uint8_t id = msgbuff->cnt;
	assert(id < CANRECVITEMCNT);
	assert(msgbuff != NULL);

	// 按照索引接收数据，存储到全局变量
	can_message_t *msg = &msgbuff->msg[id];
	status_t status = CAN_Receive(&can2_ins, RX_MAILBOX_CAN2, msg); //接收报文并重新注册回调函数
	if(status != STATUS_SUCCESS) {
		u1_printf("can2 receive failed. %d", status);
		return NULL;
	}

	// 更新索引,返回接收到的数据的指针
	msgbuff->cnt = (id + 1) % CANRECVITEMCNT;
	return msg;
}

/*CAN0回调函数*/
void CAN0_Callback_Func (uint32_t instance,can_event_t event,uint32_t buffIdx,void *flexcanState)
{
	(void)flexcanState; //此处防止警报
	(void)instance;
	(void)buffIdx;
	BaseType_t xResult;
	can_message_t* cmsg = NULL; // 存入全局变量的can数据的指针
	switch(event) //回调事件
	{
		case CAN_EVENT_RX_COMPLETE: //接收完成 事件
			cmsg = CAN0_recvin_msgbuff();
			if(cmsg == NULL){	return; }

			// 确定不是空指针
			QueueCanMsg.src = Q_SRC_CAN0;
			QueueCanMsg.item = cmsg;
			xResult = xQueueSendFromISR( CanQueue, &QueueCanMsg, &xHigherPriorityTaskWoken);
			if(pdPASS != xResult) {
//				u1_printf("can0 irq callback resulte : %d\r\n",xResult);
//				u1_printf("can0 full\n");
				return;
			}

			if( xHigherPriorityTaskWoken )
			{
				taskYIELD ();
				xHigherPriorityTaskWoken = pdFALSE;
			}
			break;
		case CAN_EVENT_TX_COMPLETE: //发送完成事件
			CAN_ConfigTxBuff(&can0_ins, TX_MAILBOX_CAN0, &Tx_buffCfg); //配置发送
			break;
		default:
			break;
	}
}

void CAN1_Callback_Func (uint32_t instance,can_event_t event,uint32_t buffIdx,void *flexcanState)
{
	(void)flexcanState;
	(void)instance;
	(void)buffIdx;
	BaseType_t xResult;
	can_message_t* cmsg = NULL; // 存入全局变量的can数据的指针
	switch(event) //回调事件
	{
		case CAN_EVENT_RX_COMPLETE: //接收完成 事件
			cmsg = CAN1_recvin_msgbuff();
			if(cmsg == NULL){	return; }

			// 确定不是空指针
			QueueCanMsg.src = Q_SRC_CAN1;
			QueueCanMsg.item = cmsg;
			xResult = xQueueSendFromISR( CanQueue, &QueueCanMsg, &xHigherPriorityTaskWoken);
			if(pdPASS != xResult) {
//				u1_printf("can1 irq callback resulte : %d\r\n",xResult);
//				u1_printf("can1 full\n");
				return;
			}

			if( xHigherPriorityTaskWoken )
			{
				taskYIELD ();
				xHigherPriorityTaskWoken = pdFALSE;
			}
			break;
		case CAN_EVENT_TX_COMPLETE: //发送完成事件
			CAN_ConfigTxBuff(&can1_ins, TX_MAILBOX_CAN1, &Tx_buffCfg); //配置发送
			break;
		default:
			break;
	}
}

void CAN2_Callback_Func (uint32_t instance,can_event_t event,uint32_t buffIdx,void *flexcanState)
{
	(void)flexcanState;
	(void)instance;
	(void)buffIdx;
	BaseType_t xResult;
	can_message_t* cmsg = NULL; // 存入全局变量的can数据的指针
	switch(event) //回调事件
	{
		case CAN_EVENT_RX_COMPLETE: //接收完成 事件
			cmsg = CAN2_recvin_msgbuff();
			if(cmsg == NULL){	return; }

			// 确定不是空指针
			QueueCanMsg.src = Q_SRC_CAN2;
			QueueCanMsg.item = cmsg;
			xResult = xQueueSendFromISR( CanQueue, &QueueCanMsg, &xHigherPriorityTaskWoken);
			if(pdPASS != xResult) {
//				u1_printf("can2 irq callback resulte : %d\r\n",xResult);
//				u1_printf("can2 full\n");
				return;
			}

			if( xHigherPriorityTaskWoken )
			{
				taskYIELD ();
				xHigherPriorityTaskWoken = pdFALSE;
			}
			break;
		case CAN_EVENT_TX_COMPLETE: //发送完成事件
			CAN_ConfigTxBuff(&can2_ins, TX_MAILBOX_CAN2, &Tx_buffCfg); //配置发送
			break;
		default:
			break;
	}
	//	u1_printf("can1 buf full,recv mesg failed.\n");
}

void CANQueueInit()
{
	if(CanQueue == NULL){
		CanQueue = xQueueCreate(CANRECVITEMCNT, sizeof(QCanMsg));
		if(CanQueue == NULL) {
		  u1_printf("creat queue canrecv filed, and can init stop\n");
		}
	}

}
void CAN0_Init(void)
{
	status_t s;
	  CAN_Init(&can0_ins, &can_config0);

	  s = CAN_ConfigRxBuff(&can0_ins, RX_MAILBOX_CAN0, &Rx_buffCfg, Rx_Filter); //注册接收配置和MSGID过滤器(如过滤器配置为0x1，则只接受msgid 0x1发来的报文)
	  if(s != STATUS_SUCCESS){
		  u1_printf("can config recv buff failed. %d", s);
	  }
	  s = CAN_ConfigTxBuff(&can0_ins, TX_MAILBOX_CAN0, &Tx_buffCfg); //配置发送
	  if(s != STATUS_SUCCESS){
		  u1_printf("can config send buff failed. %d", s);
	  }

	  CANQueueInit();
	  /*设置MSGID的掩码，掩码粗略可以理解为对11bit MSGID地址的过滤
	   如果某bit位需要过滤设置为1,不过滤设置为0,例如掩码设置为0x7ff则过滤全部标准id,如果设置为0x7fe,这只能接受0x01的报文(不存在0x0的地址)*/
	  CAN_SetRxFilter(&can0_ins,CAN_MSG_ID_STD,RX_MAILBOX_CAN0,CAN0_MASK); //设置MSGID掩码，
	  CAN_InstallEventCallback(&can0_ins,&CAN0_Callback_Func,NULL); //注册回调函数
//	  CAN0_recvin_msgbuff();
//	  CAN_Receive(&can0_ins, RX_MAILBOX_CAN0, &canCan0MsgBuff[0].recvMsg); //*****重点****此函数不只有接收作用 还有续订回调函数的作用.
	  INT_SYS_SetPriority(CAN0_ORed_0_15_MB_IRQn, 0x0a); // freertos 支持的中断优先级为 1~0x0f 这里默认为0，需要改成 0x01~0x0f中间的数据
}


void CAN1_Init(void)
{
	  CAN_Init(&can1_ins, &can_config1);

	  CAN_ConfigRxBuff(&can1_ins, RX_MAILBOX_CAN1, &Rx_buffCfg, Rx_Filter);
	  CAN_ConfigTxBuff(&can1_ins, TX_MAILBOX_CAN1, &Tx_buffCfg);
	  CAN_SetRxFilter(&can1_ins,CAN_MSG_ID_STD,RX_MAILBOX_CAN1,CAN1_MASK);
	  CAN_InstallEventCallback(&can1_ins,&CAN1_Callback_Func,(void*)0);
//	  CAN1_recvin_msgbuff();
//	  CAN_Receive(&can1_ins, RX_MAILBOX_CAN1, &recvMsg_CAN1);
	  CANQueueInit();
	  INT_SYS_SetPriority(CAN1_ORed_0_15_MB_IRQn, 0x0a); // freertos 支持的中断优先级为 1~0x0f 这里默认为0，需要改成 0x01~0x0f中间的数据
}


void CAN2_Init(void)
{
	  CAN_Init(&can2_ins, &can_config2);

	  CAN_ConfigRxBuff(&can2_ins, RX_MAILBOX_CAN2, &Rx_buffCfg, Rx_Filter);
	  CAN_ConfigTxBuff(&can2_ins, TX_MAILBOX_CAN2, &Tx_buffCfg);
	  CAN_SetRxFilter(&can2_ins,CAN_MSG_ID_STD,RX_MAILBOX_CAN2,CAN2_MASK);
	  CAN_InstallEventCallback(&can2_ins,&CAN2_Callback_Func, NULL);
//	  CAN2_recvin_msgbuff();
//	  CAN_Receive(&can2_ins, RX_MAILBOX_CAN2, &recvMsg_CAN2);
	  CANQueueInit();
	  INT_SYS_SetPriority(CAN2_ORed_0_15_MB_IRQn, 0x0a); // freertos 支持的中断优先级为 1~0x0f 这里默认为0，需要改成 0x01~0x0f中间的数据
}


