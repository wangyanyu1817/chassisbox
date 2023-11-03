/*
 *  canbus.h can初始化以及回调处理
 * */

#ifndef CANBUS_H
#define CANBUS_H


#include "sdk_project_config.h"
#define MAX_CAN_NODE 0x80

typedef uint32_t CanId;
#define MAX_CAN_NODE 0x80

#define RX_MAILBOX_CAN0  (0UL)
#define TX_MAILBOX_CAN0  (1UL)

#define RX_MAILBOX_CAN1  (2UL)
#define TX_MAILBOX_CAN1  (3UL)

#define RX_MAILBOX_CAN2  (4UL)
#define TX_MAILBOX_CAN2  (5UL)

//#define CAN0_RECV_READY (1 << 0)
//#define CAN1_RECV_READY (1 << 1)
//#define CAN2_RECV_READY (1 << 2)

#define CAN0_MASK  (~0x27U)
#define CAN1_MASK  (~0x78FU)
#define CAN2_MASK  0x00U

#define CANRECVITEMCNT 4
#define CANCNT 3

#define can0_ins can_instance0
#define can1_ins can_instance1
#define can2_ins can_instance2

typedef enum {
	Q_SRC_CAN0 = 0,
	Q_SRC_CAN1,
	Q_SRC_CAN2,
} Q_SRC;

// can帧存到全局变量
//typedef struct {
//	uint8_t in_use;
//	can_message_t msg;
//} CanRecvItem;

// 修改为数组中包含can array
typedef struct {
	uint8_t cnt; // 0~CANRECVITEMCNT 作为索引，can数据轮流放到数组中
//	uint8_t in_use;
	can_message_t msg[CANRECVITEMCNT];
} CanRecvItem;

// can帧放到队列
typedef struct {
	Q_SRC src;
	can_message_t *item;
} QCanMsg;

typedef struct {
	uint32_t id;
	uint32_t mask;
	void (*callback)(can_message_t *msg);
}can_recv_callback_t;

typedef struct {
	uint32_t cnt;
	uint32_t miss_callback_cnt;
	uint32_t recv_fail_cnt;
	can_recv_callback_t *callback;
}can_callback_map_t;

//extern EventGroupHandle_t canrecv;
//extern QueueHandle_t CanQueue;
//extern CanRecvItem Can0MsgBuff[];
//extern CanRecvItem Can1MsgBuff[];
//extern CanRecvItem Can2MsgBuff[];


void CAN0_Init(void);
void CAN1_Init(void);
void CAN2_Init(void);
can_message_t* CAN0_recvin_msgbuff();
can_message_t* CAN1_recvin_msgbuff();
can_message_t* CAN2_recvin_msgbuff();
#endif
