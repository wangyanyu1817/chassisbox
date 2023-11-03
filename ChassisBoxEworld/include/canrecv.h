// 接收到can事件之后，根据id调用回调
#ifndef CAN_RECV_H
#define CAN_RECV_H

#include "canbus.h"

#define CAN_ID_MAX 0x7F
#define CAN_FRAME_MAX 0x30 // 最大是0X7F CAN ID的范围

typedef void (*CanFrameCallback)(can_message_t *msg);
typedef uint8_t CanFrameSize;

typedef struct {
	CanId id;
	CanFrameCallback callback;
}CanFrameHandle;

// can id与callback对应表
typedef struct {
	CanFrameHandle buff[CAN_FRAME_MAX];
	CanFrameSize len;
}CanFrame;

// can 接收需要的变量，接收就绪事件的有效位，id与回调映射表，等待事件超时时间，can接收缓存区指针
typedef struct {
	char *name;
	EventBits_t event;
	CanFrame *frame;
	TickType_t timeout; // ms
	CanRecvItem *msgbuff;
}CanTaskCfg;

Result_t can0_frame_subscribe(CanId id, CanFrameCallback callback);
Result_t can1_frame_subscribe(CanId id, CanFrameCallback callback);
Result_t can2_frame_subscribe(CanId id, CanFrameCallback callback);
void CAN_queue_recv_task( void *pvParameters );

#endif
