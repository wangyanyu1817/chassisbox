
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
//#include "event_groups.h"
#include "FreeRTOS.h"
#include "status.h"
#include "errcode.h"
#include "uart.h"
#include "util.h"
#include "canrecv.h"

char CAN0NAME[] = "CAN0";
char CAN1NAME[] = "CAN1";
char CAN2NAME[] = "CAN2";

CanFrame can0frame;
CanFrame can1frame;
CanFrame can2frame;

CanTaskCfg CAN0CFG; // 结构体中包括
CanTaskCfg CAN1CFG;
CanTaskCfg CAN2CFG;

TickType_t CanRecvTicksToWait;
QCanMsg can_queue_itme;

void init_cancfg()
{
	CAN0CFG.name = CAN0NAME;
//	CAN0CFG.event = CAN0_RECV_READY;
	CAN0CFG.frame = &can0frame;
	CAN0CFG.msgbuff = Can0MsgBuff;
	CAN0CFG.timeout = 1000;

	CAN1CFG.name = CAN1NAME;
//	CAN1CFG.event = CAN1_RECV_READY;
	CAN1CFG.frame = &can1frame;
	CAN1CFG.msgbuff = Can1MsgBuff;
	CAN1CFG.timeout = 1000;

	CAN2CFG.name = CAN2NAME;
//	CAN2CFG.event = CAN2_RECV_READY;
	CAN2CFG.frame = &can2frame;
	CAN2CFG.msgbuff = Can2MsgBuff;
	CAN2CFG.timeout = 1000;
}

// 插入排序
void insertion_sort(CanFrameHandle arr[], CanFrameSize len)
{
	CanFrameSize i,j;
	CanFrameHandle temp;
    for (i=1;i<len;i++){
            temp.id = arr[i].id;
            temp.callback = arr[i].callback;
            for (j=i;j>0 && arr[j-1].id > temp.id ;j--){
            	arr[j].id = arr[j-1].id;
            	arr[j].callback = arr[j-1].callback;
            };
            arr[j].id = temp.id;
            arr[j].callback = temp.callback;
    }
}
// 二分查找
//实现二分查找算法，ele 表示要查找的目标元素，[p,q] 指定查找区域
int binary_search(CanFrameHandle *arr,CanFrameSize p,CanFrameSize q,CanId ele) {
    int mid = 0;
    //如果[p,q] 不存在，返回 -1
    if (p > q) {
        return -1;
    }
    // 找到中间元素所在的位置
    mid = p + (q - p) / 2;
    //递归的出口
    if (ele == arr[mid].id) {
        return mid;
    }
    //比较 ele 和 arr[mid] 的值，缩小 ele 可能存在的区域
    if (ele < arr[mid].id) {
        //新的搜索区域为 [p,mid-1]
        return binary_search(arr, p, mid - 1, ele);
    }
    else {
        //新的搜索区域为 [mid+1,q]
        return binary_search(arr, mid + 1, q, ele);
    }
}

Result_t can0_frame_subscribe(CanId id, CanFrameCallback callback)
{
	assert(callback != NULL);
	assert(can0frame.len < CAN_FRAME_MAX);
	CanFrameSize len = can0frame.len;
	can0frame.buff[len].id = id;
	can0frame.buff[len].callback = callback;
	can0frame.len++;
	insertion_sort(can0frame.buff, can0frame.len);
	return SUCCESS;
}
Result_t can1_frame_subscribe(CanId id, CanFrameCallback callback)
{
	assert(callback != NULL);
	assert(can1frame.len < CAN_FRAME_MAX);
	CanFrameSize len = can1frame.len;
	can1frame.buff[len].id = id;
	can1frame.buff[len].callback = callback;
	can1frame.len++;
	insertion_sort(can1frame.buff, can1frame.len);
	return SUCCESS;
}
Result_t can2_frame_subscribe(CanId id, CanFrameCallback callback)
{
	assert(callback != NULL);
	assert(can2frame.len < CAN_FRAME_MAX);
	CanFrameSize len = can2frame.len;
	can2frame.buff[len].id = id;
	can2frame.buff[len].callback = callback;
	can2frame.len++;
	insertion_sort(can2frame.buff, can2frame.len);
	return SUCCESS;
}
// 从长度为len的buff中查找id对应的回调函数
int find_callback(CanFrameHandle *buff, CanFrameSize len, CanId id, CanFrameCallback *callback)
{
	assert(buff != NULL);
//	assert(len > 0);
//	assert(id > 0);
	if(len == 0){
		return CAN_FIND_CB_BUFF_EMPTY_CODE;
	}
	int ret = binary_search(buff, 0, len, id);
	if (ret == -1) {
		return CAN_FIND_CALLBACK_FALIED_CODE;
	}
	if (ret >= len) {
		return CAN_FIND_CB_ID_ERR_CODE;
	}
	*callback = buff[ret].callback;
	return SUCCESS;
}

void CANx_frame_handle(const char name[], CanFrame* canframe,can_message_t *msg)
{
	CanFrameCallback callback;
	Result_t ret = SUCCESS;
	ret = find_callback(canframe->buff, canframe->len, msg->id, &callback);
	if(ret != SUCCESS) {
		u1_printf("%s find callback failed\n",name);
		if(ret == CAN_FIND_CALLBACK_FALIED_CODE) {
			u1_printf("Can id: %ld Err: %s\n",msg->id, CAN_FIND_CALLBACK_FALIED_STR);
		} else {
			u1_printf("Can id: %ld ErrCode: %d, Err: %s\n",msg->id, ret, UNKNOWN_FAILED_STR);
		}
	}

//	ret = callback(msg);
//	if(ret != SUCCESS) {
//		u1_printf("%s exec callback failed\n",name);
//		u1_printf("Can id: %d ErrCode: Err: %s\n",msg->id, ret, UNKNOWN_FAILED_STR);
//	}
	callback(msg);

}

void CAN_frame_handle(CanFrame* can, can_message_t *msg)
{
	CanFrameCallback callback = NULL;
	Result_t ret = SUCCESS;
//	u1_printf("can recv data");
//	u1_printf("cs: 0x%x id: %d len: %d data: [", msg->cs, msg->id, msg->length);
//	for(size_t i = 0; i < msg->length; i++) {
//		u1_printf("0x%x ",msg->data[i]);
//	}
//	u1_printf("]");
	if(can == &can0frame) {
		ret = find_callback(can0frame.buff, can->len, msg->id, &callback);
		if(ret != SUCCESS) {
			u1_printf("Can0 failed. can not find id: 0x%lx callback\n",msg->id);
		}
	} else if (can == &can1frame) {
		ret = find_callback(can1frame.buff, can->len, msg->id, &callback);
		if(ret != SUCCESS) {
			u1_printf("Can1 failed can not find id: 0x%lx callback\n",msg->id);
		}
	} else if (can == &can2frame) {
		ret = find_callback(can2frame.buff, can->len, msg->id, &callback);
		if(ret != SUCCESS) {
			u1_printf("Can2 failed can not find id: 0x%lx callback\n",msg->id);
		}
	} else {
		u1_printf("unknown can failed\n");
	}
//	if(ret == CAN_FIND_CALLBACK_FALIED_CODE) {
//		u1_printf("Can id: %d Err: %s\n",msg->id, CAN_FIND_CALLBACK_FALIED_STR);
//	} else {
//		u1_printf("Can id: %d ErrCode: %d Err: %s\n",msg->id, ret, UNKNOWN_FAILED_STR);
//	}

//	ret = callback(msg);
//	if(ret != SUCCESS) {
//		if(can == &can0frame) {
//			u1_printf("Can0 failed\n");
//		} else if (can == &can1frame) {
//			u1_printf("Can1 failed\n");
//		} else if (can == &can2frame) {
//			u1_printf("Can2 failed\n");
//		} else {
//			u1_printf("unknown can failed\n");
//		}
//		u1_printf("Can id: %d ErrCode: Err: %s\n",msg->id, ret, UNKNOWN_FAILED_STR);
//	}
	if(callback != NULL){
		callback(msg);
	}
}

// 从队列接收指针
void CAN_queue_recv_task( void *pvParameters )
{
	(void) pvParameters;
	BaseType_t xResult = pdPASS;
	CanRecvTicksToWait = pdMS_TO_TICKS( 3000UL );

	while(1)
	{
		xResult = xQueueReceive( CanQueue, (void *)&can_queue_itme, CanRecvTicksToWait);
		if( xResult == pdPASS )
		{
			/* 读到了数据 */
//			u1_printf("Get: ");
//			if(can_queue_itme.src == Q_SRC_CAN0){
//				can_queue_itme.item->in_use = 0;
//				CAN_frame_handle(&can0frame, &can_queue_itme.item->msg);
//			} else if(can_queue_itme.src == Q_SRC_CAN1){
//				can_queue_itme.item->in_use = 0;
//				CAN_frame_handle(&can1frame, &can_queue_itme.item->msg);
//			} else if(can_queue_itme.src == Q_SRC_CAN2){
//				can_queue_itme.item->in_use = 0;
//				CAN_frame_handle(&can2frame, &can_queue_itme.item->msg);
//			} else {
//				u1_printf("recv unkonwn src from can queue\r\n");
//			}
			if(can_queue_itme.src == Q_SRC_CAN0){
				CAN_frame_handle(&can0frame, can_queue_itme.item);
			} else if(can_queue_itme.src == Q_SRC_CAN1){
				CAN_frame_handle(&can1frame, can_queue_itme.item);
			} else if(can_queue_itme.src == Q_SRC_CAN2){
				CAN_frame_handle(&can2frame, can_queue_itme.item);
			} else {
				u1_printf("recv unkonwn src from can queue\r\n");
			}
		}
		else
		{
			/* 没读到数据 */
			u1_printf( "Could not receive from the queue.\r\n" );
		}
	}
}
////单任务执行can0~2的接收回调
//void CAN_event_recv_task( void *pvParameters )
//{
//	(void) pvParameters;
//	const TickType_t xTicksToWait = 1000 / portTICK_PERIOD_MS;
//	EventBits_t uxBits;
//
//	while(1)
//	{
////		TODO: can0数据没有被处理
//		uxBits = xEventGroupWaitBits(
//				canrecv,	// The event group being tested.
//				CAN0_RECV_READY | CAN1_RECV_READY | CAN2_RECV_READY,	// The bits within the event group to wait for.
//				pdTRUE,			// BIT should be cleared before returning.
//				pdFALSE,		// Don't wait for both bits, either bit will do.
//				xTicksToWait );	// Wait a maximum of 100ms for either bit to be set.
//
//		if( ( uxBits & CAN0_RECV_READY ) != 0 ) {
//			for(int i = 0; i < CANRECVITEMCNT; i++) {
//				if(Can0MsgBuff[i].in_use != 0) {
//					can_message_t * msg = &Can0MsgBuff[i].msg;
//					CAN_frame_handle(&can0frame, msg);
//					Can0MsgBuff[i].in_use = 0;
//				}
//			}
//		}
//		if( ( uxBits & CAN1_RECV_READY ) != 0 ) {
//			for(int i = 0; i < CANRECVITEMCNT; i++) {
//				if(Can1MsgBuff[i].in_use != 0) {
//					can_message_t * msg = &Can1MsgBuff[i].msg;
//					CAN_frame_handle(&can1frame, msg);
//					Can1MsgBuff[i].in_use = 0;
//				}
//			}
//		}
//		if( ( uxBits & CAN2_RECV_READY ) != 0 ) {
//			for(int i = 0; i < CANRECVITEMCNT; i++) {
//				if(Can2MsgBuff[i].in_use != 0) {
//					can_message_t * msg = &Can2MsgBuff[i].msg;
//					CAN_frame_handle(&can2frame, msg);
//					Can2MsgBuff[i].in_use = 0;
//				}
//			}
//		}
//		else
//		{
//			// xEventGroupWaitBits() returned because xTicksToWait ticks passed
//			// without either CAN0_RECV_READY | CAN1_RECV_READY | CAN2_RECV_READY becoming set.
//		}
//	}
//}
//// 读取配置 设置并运行多个can接收回调任务
//void CANx_recv_task(void *pvParameters)
//{
//	const TickType_t xTicksToWait = 1000 / portTICK_PERIOD_MS;
//	assert(pvParameters != NULL);
//	if(pvParameters == NULL){
//		u1_printf("CANx_recv_task parameter null\n");
//	}
//	CanTaskCfg *cfg = (CanTaskCfg *)pvParameters;
//	EventBits_t uxBits, event = cfg->event;
//	CanFrame *canframe = cfg->frame;
//	CanRecvItem *canmsgbuff = cfg->msgbuff;
//
//	while(1)
//	{
//		uxBits = xEventGroupWaitBits(
//						canrecv,	// The event group being tested.
//						CAN0_RECV_READY | CAN1_RECV_READY | CAN2_RECV_READY,	// The bits within the event group to wait for.
//						pdTRUE,			// BIT_0 and BIT_4 should be cleared before returning.
//						pdFALSE,		// Don't wait for both bits, either bit will do.
//						xTicksToWait );	// Wait a maximum of 100ms for either bit to be set.
//		if( ( uxBits & event ) != 0 ) {
//			for(int i = 0; i < CANRECVITEMCNT; i++) {
//				if(canmsgbuff[i].in_use != 0) {
//					can_message_t * msg = &canmsgbuff[i].msg;
//					CANx_frame_handle(cfg->name, canframe, msg);
//					canmsgbuff[i].in_use = 0;
//				}
//			}
//		}
//	}
//}
