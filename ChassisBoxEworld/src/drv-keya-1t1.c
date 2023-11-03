/*
 * drv_keya_1t1.c
 *
 *  Created on: 2023年2月10日
 *      Author: wangyanyu
 */
#include <stdint.h>
#include <stdlib.h>

#include "FreeRTOS.h"
#include "sdk_project_config.h"
#include "timers.h"

#include "math.h"
#include "assert.h"

#include "errcode.h"
#include "util.h"
#include "drv-keya-1t1.h"
#include "uart.h"
#include "canbus.h"
#include "canrecv.h"

char KEYANAME[] = "keya motor";
uint8_t MOTORADDR[MOTOR_CNT]; // 默认地址是序号+1，如果其他地址保存到这个变量中
KeYaState MOTORKEYA[MOTOR_CNT];
TickType_t KEYA_CAN_SEND_BLOCK_TIMEOUT;
//const TickType_t KEYA_CAN_SEND_BLOCK_TIMEOUT = DRV_KEYA_CAN_TIMEOUT;
TickType_t KEYA_DEV_TIMEOUT;

static int keya_init_flag = pdFALSE;

TimerHandle_t keyaTimer = NULL;

//Result_t keya_init();
void keya_start();
void keya_stop(size_t i);
void keya_get_state(KeYaGetArg req, uint32_t buf[], size_t len);
void CanRecvCallback( can_message_t *msg );
void KeYaTimerCallback( TimerHandle_t xTimer );
void keya_set_pdo_period(can_message_t *msg, CanId addr);
void keya_net_node_start(can_message_t *msg, CanId addr);
void keya_enable(can_message_t *msg, CanId addr);
void keya_disable(can_message_t *msg, CanId addr);
void keya_pdo_speed(can_message_t *msg, CanId addr, Speed s);

Result_t keya_init()
{
	Result_t result = SUCCESS;
//	KEYA_CAN_SEND_BLOCK_TIMEOUT = pdMS_TO_TICKS(DRV_KEYA_CAN_TIMEOUT);
	KEYA_CAN_SEND_BLOCK_TIMEOUT = DRV_KEYA_CAN_TIMEOUT;
	KEYA_DEV_TIMEOUT = pdMS_TO_TICKS(MOTOR_TIMEOUT);
	for(size_t i = 0; i < MOTOR_CNT; i++) {
		MOTORKEYA[i].addr = i + 1; // TODO: 改地址
		MOTORKEYA[i].online = 0;
		MOTORKEYA[i].state = Installing;

		MOTORKEYA[i].timer_id = get_timer_unique_id();
		MOTORKEYA[i].timer = xTimerCreate(
										"motor keya timer", // Just a text name, not used by the kernel.
										KEYA_DEV_TIMEOUT,      // The timer period in ticks.
										pdTRUE,			 // The timers will auto-reload themselves when they expire.
										&MOTORKEYA[i].timer_id, // Assign each timer a unique id equal to its array index.
										KeYaTimerCallback	 // Each timer calls the same callback when it expires.
										);
		if(MOTORKEYA[i].timer == NULL) {
			u1_printf("%s %d create timer failed\n",KEYANAME,i);
			result = MOTOR_SET_TIMER_FAILED_CODE;
		} else {
			if( xTimerStart(MOTORKEYA[i].timer, 10 ) != pdPASS ) {
				u1_printf("%s %d start timer failed\n",KEYANAME,i);
				result = MOTOR_START_TIMER_FAILE_CODE;
			}
		}
		Result_t ret = DRV_KEYA_CAN_SUBSCRIBE(MOTORKEYA[i].addr + DRV_KEYA_MOVE_CAN_BASE, CanRecvCallback);
		if(ret != SUCCESS) {
			u1_printf("subscribe 0x%x failed, %d", MOTORKEYA[i].addr + DRV_KEYA_MOVE_CAN_BASE, ret);
		}
		ret = DRV_KEYA_CAN_SUBSCRIBE(MOTORKEYA[i].addr + DRV_KEYA_DEV_CAN_BASE, CanRecvCallback);
		if(ret != SUCCESS) {
			u1_printf("subscribe 0x%x failed, %d", MOTORKEYA[i].addr + DRV_KEYA_DEV_CAN_BASE, ret);
		}
		ret = DRV_KEYA_CAN_SUBSCRIBE(MOTORKEYA[i].addr + DRV_KEYA_UNUSE_CAN_BASE, CanRecvCallback);
		if(ret != SUCCESS) {
			u1_printf("subscribe 0x%x failed, %d", MOTORKEYA[i].addr + DRV_KEYA_UNUSE_CAN_BASE, ret);
		}
		ret = DRV_KEYA_CAN_SUBSCRIBE(MOTORKEYA[i].addr + DRV_KEYA_HEARTBEAT_CAN_BASE, CanRecvCallback);
		if(ret != SUCCESS) {
			u1_printf("subscribe 0x%x failed, %d", MOTORKEYA[i].addr + DRV_KEYA_HEARTBEAT_CAN_BASE, ret);
		}
		ret = DRV_KEYA_CAN_SUBSCRIBE(MOTORKEYA[i].addr + DRV_KEYA_DEV_CAN_SDO_ACK_BASE, CanRecvCallback);
		if(ret != SUCCESS) {
			u1_printf("subscribe 0x%x failed, %d", MOTORKEYA[i].addr + DRV_KEYA_DEV_CAN_SDO_ACK_BASE, ret);
		}
		MOTORKEYA[i].state = preCharge;
	}
	keya_init_flag = pdTRUE;
	return result;
}

void keya_start()
{
	keya_poweroff();
	vTaskDelay((TickType_t)5000);
	keya_poweron();
}

Result_t keya_send_speed(size_t i, Speed speed)
{
	can_message_t msg;
	Result_t status;
	status = CAN_GetTransferStatus(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX);
	if(status != STATUS_SUCCESS){
		return status;
	}
	keya_pdo_speed(&msg, MOTORKEYA[i].addr, speed);
	status = CAN_SendBlocking(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX, &msg,KEYA_CAN_SEND_BLOCK_TIMEOUT);
	if(status != STATUS_SUCCESS) {
		u1_printf("drv keya send speed filed");
	}
	return (status == STATUS_SUCCESS) ? SUCCESS : MOTOR_SET_SPEED_FAILED_CODE;
}

static void keya_update(size_t i)
{
	can_message_t msg;
	status_t status;
//	for(size_t i = 0; i < MOTOR_CNT; i++) {
//		if(i % 2 == 0){
//			keya_send_speed(i, -500);
//		} else {
//			keya_send_speed(i, 500);
//		}
//	}
	if(MOTORKEYA[i].dev.enable == 0 || MOTORKEYA[i].dev.error != 0){
		keya_net_node_start(&msg, MOTORKEYA[i].addr);
		status = CAN_SendBlocking(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX, &msg,KEYA_CAN_SEND_BLOCK_TIMEOUT);
		if(status != STATUS_SUCCESS) {
			u1_printf("drv keya send open node filed . status 0x%x\r\n", status);
		}
//		vTaskDelay((TickType_t)200);

		keya_disable(&msg, MOTORKEYA[i].addr);
//		status = CAN_GetTransferStatus(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX);
//		if(status != STATUS_SUCCESS) {
//			u1_printf("drv keya send disable filed . status 0x%x\r\n");
//		}
//		while(CAN_GetTransferStatus(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX) != STATUS_SUCCESS){
//			u1_printf("drv keya wait send complite. status 0x%x\r\n", status);
//			vTaskDelay((TickType_t)20);
//		}
		status = CAN_SendBlocking(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX, &msg,KEYA_CAN_SEND_BLOCK_TIMEOUT);
		if(status != STATUS_SUCCESS) {
			u1_printf("drv keya send disable filed . status 0x%x\r\n", status);
		}

		keya_enable(&msg, MOTORKEYA[i].addr);
//		while(CAN_GetTransferStatus(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX) != STATUS_SUCCESS){
//			vTaskDelay((TickType_t)20);
//		}
		status = CAN_SendBlocking(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX, &msg,KEYA_CAN_SEND_BLOCK_TIMEOUT);
		if(status != STATUS_SUCCESS) {
			u1_printf("drv keya send enable filed . status 0x%x\r\n", status);
		}


		keya_set_pdo_period(&msg, MOTORKEYA[i].addr);
//		while(CAN_GetTransferStatus(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX) != STATUS_SUCCESS){
//			vTaskDelay((TickType_t)20);
//		}
		status = CAN_SendBlocking(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX, &msg,KEYA_CAN_SEND_BLOCK_TIMEOUT);
		if(status != STATUS_SUCCESS) {
			u1_printf("drv keya send pdo period filed . status 0x%x\r\n", status);
		}
//		vTaskDelay((TickType_t)200);
	}
}

void keya_reset(size_t i)
{
//	for(size_t i = 0; i < MOTOR_CNT; i++) {
		keya_stop(i);
		keya_start(i);
//	}
}

void keya_stop(size_t i)
{
	can_message_t msg;
	keya_disable(&msg, MOTORKEYA[i].addr);
	CAN_SendBlocking(&DRV_KEYA_CAN_INS, DRV_KEYA_CAN_SEND_MAILBOX, &msg,KEYA_CAN_SEND_BLOCK_TIMEOUT);
	MOTORKEYA[i].dev.enable = 0;
	MOTORKEYA[i].dev.error = 0;
}

void keya_get_state(KeYaGetArg req, uint32_t buf[], size_t len) {
	assert(len >= MOTOR_CNT);
	assert(buf != NULL);
	assert(req == Online || req == ArgEnable || req == Error || req == ArgSpeed || req == Current || req == Poi || req == Vol || req == Tem);

	for(size_t i = 0; i < MOTOR_CNT; i++) {
		switch(req){
			case Online: buf[i] = MOTORKEYA[i].online; break;
			case ArgEnable: buf[i] = MOTORKEYA[i].dev.enable; break;
			case Error: buf[i] = MOTORKEYA[i].dev.error; break;
			case Vol: buf[i] = MOTORKEYA[i].dev.vol; break;
			case Tem: buf[i] = MOTORKEYA[i].dev.tem; break;
			case ArgSpeed: buf[i] = MOTORKEYA[i].move.speed; break;
			case Current: buf[i] = MOTORKEYA[i].move.current; break;
			case Poi: buf[i] = MOTORKEYA[i].move.poi; break;
		}
	}
}

// TODO: 修改为定时器，减小内存使用, 2023年8月16日
void keya_task(void *pvParameters)
{
	assert(keya_init_flag == pdTRUE);
	(void )pvParameters;
	for(size_t i = 0; i < MOTOR_CNT; i++) {
//		keya_reset(i);
	}

	while(1)
	{
		for(size_t i = 0; i < MOTOR_CNT; i++) {
//			u1_printf("keya task update addr %d\r\n", i);
			keya_update(i);
		}

		vTaskDelay((TickType_t)200);
	}
}
void keya_timer_callback(TimerHandle_t xTimer)
{
	for(size_t i = 0; i < MOTOR_CNT; i++) {
//		u1_printf("keya task update addr %d\r\n", i);
		keya_update(i);
	}
}
KeYaState *CanFindIns(uint16_t addr)
{
	KeYaState *ins;
	for(uint8_t i = 0; i < MOTOR_CNT; i++){
		if(MOTORKEYA[i].addr == addr) {
			ins = &MOTORKEYA[i];
		}
	}
	if(ins == NULL){
		u1_printf("unkown can msg");
		return NULL;
	}
	if(xTimerReset(ins->timer, 10) != pdPASS) {
		u1_printf("keya reset timer failed\n");
//		return;
	}
	return ins;
}
void CanRecvCallback( can_message_t *msg )
{
//	u1_printf("on motor keya can recv callback\n");
//	u1_printf("cs: 0x%x id: %x len: %d data: [", msg->cs, msg->id, msg->length);
//	for(size_t i = 0; i < msg->length; i++) {
//		u1_printf("0x%x ",msg->data[i]);
//	}
//	u1_printf("]");
//	float tmp = 0.0;
	KeYaState *ins = NULL;
	uint8_t *data = msg->data;

	//查找变量
	if(msg->id > DRV_KEYA_HEARTBEAT_CAN_BASE && msg->id < (DRV_KEYA_HEARTBEAT_CAN_BASE + MAX_CAN_NODE)) { // 心跳报文
		ins = CanFindIns(msg->id - DRV_KEYA_HEARTBEAT_CAN_BASE);
		if(ins == NULL) {
			u1_printf("keya can callback not find id 0x%lx, base id 0x%x\r\n", msg->id, DRV_KEYA_HEARTBEAT_CAN_BASE);
			return;
		}
		ins->online = 1;

	} else if(msg->id > DRV_KEYA_DEV_CAN_BASE && msg->id < (DRV_KEYA_DEV_CAN_BASE + MAX_CAN_NODE)) { // 设备报文，包括错误码，使能标志，电压
		ins = CanFindIns(msg->id - DRV_KEYA_DEV_CAN_BASE);
		if(ins == NULL) {
			u1_printf("keya can callback not find id 0x%lx, base id 0x%x\r\n", msg->id, DRV_KEYA_DEV_CAN_BASE);
			return;
		}
		KeYaDev *dev = &ins->dev;
		dev->error = (uint16_t) (data[1] << 8) | (data[0] & 0xfe);
		dev->enable = (data[0] & 0x01) != 0 ? 0 : 1;
		dev->vol = (data[5] << 8) | data[4];
		dev->tem = data[6];

	} else if(msg->id > DRV_KEYA_MOVE_CAN_BASE && msg->id < (DRV_KEYA_MOVE_CAN_BASE + MAX_CAN_NODE)) { // 运动报文，包括速度、电流、脉冲
		ins = CanFindIns(msg->id - DRV_KEYA_MOVE_CAN_BASE);
		if(ins == NULL) {
			u1_printf("keya can callback not find id 0x%lx, base id 0x%x\r\n", msg->id, DRV_KEYA_MOVE_CAN_BASE);
			return;
		}
		KeYaMove *move = &ins->move;
		move->speed = data[1] << 8 | data[0];
		move->current = data[3] << 8 | data[2];
		move->poi = data[7] << 24 | data[6] << 16 | data[5] << 8 | data[4];
	} else if(msg->id > DRV_KEYA_DEV_CAN_SDO_ACK_BASE && msg->id < (DRV_KEYA_DEV_CAN_SDO_ACK_BASE + MAX_CAN_NODE)) { // sdo 应答
		ins = CanFindIns(msg->id - DRV_KEYA_DEV_CAN_SDO_ACK_BASE);
		if(ins == NULL) {
			u1_printf("keya can callback not find id 0x%lx, base id 0x%x\r\n", msg->id, DRV_KEYA_DEV_CAN_SDO_ACK_BASE);
			return;
		}
		if(msg->data[0] == 0x60) {
//			u1_printf(" sdo ack SUCCESS,obj: 0x%x%x\r\n", msg->data[2], msg->data[1]);
		} else if (msg->data[0] == 0x80) {
			u1_printf(" sdo ack failed. cs: 0x%lx id: %lx len: %d data: [", msg->cs, msg->id, msg->length);
			for(size_t i = 0; i < msg->length; i++) {
				u1_printf("0x%x ",msg->data[i]);
			}
		} else {
			u1_printf("unknown sdo ack result cs: 0x%lx id: %lx len: %d data: [", msg->cs, msg->id, msg->length);
			for(size_t i = 0; i < msg->length; i++) {
				u1_printf("0x%x ",msg->data[i]);
			}
		}
	} else if(msg->id > DRV_KEYA_UNUSE_CAN_BASE && msg->id < (DRV_KEYA_UNUSE_CAN_BASE + MAX_CAN_NODE)) { // 不需要处理

	} else {
		u1_printf("unknown id. 0x%lx\r\n", msg->id);
	}
}


void KeYaTimerCallback( TimerHandle_t xTimer )
{

//	u1_printf("on dvr keya timer,\n");

//	void * id = pvTimerGetTimerID(xTimer);
	for(size_t i = 0; i < MOTOR_CNT; i++) {
		if(MOTORKEYA[i].timer == xTimer) {
//			u1_printf("on dvr keya timer,%d \n", MOTORKEYA[i].addr);
			MOTORKEYA[i].online = 0;
		}
	}
}

void keya_set_pdo_period(can_message_t *msg, CanId addr)
{
	msg->cs = 0;
	msg->id = addr + 0x600;
	msg->data[0] = 0x2B;
	msg->data[1] = 0x00;
	msg->data[2] = 0x18;
	msg->data[3] = 0x05;
	msg->data[4] = 0x28;
	msg->data[5] = 0x00;
	msg->data[6] = 0x00;
	msg->data[7] = 0x00;
	msg->length = 8;
}
void keya_net_node_start(can_message_t *msg, CanId addr)
{
	msg->cs = 0;
	msg->id = 0x00;
	msg->data[0] = 0x01;
	msg->data[1] = addr;
	msg->length = 2;
}
void keya_enable(can_message_t *msg, CanId addr)
{
	msg->cs = 0;
	msg->id = addr + 0x200;
	msg->data[0] = 0x01;
	msg->data[1] = 0x20;
	msg->data[2] = 0x0D;
	msg->data[3] = 0x03;
	msg->data[4] = 0x00;
	msg->data[5] = 0x00;
	msg->data[6] = 0x00;
	msg->data[7] = 0x00;
	msg->length = 8;
}
void keya_disable(can_message_t *msg, CanId addr)
{
	msg->cs = 0;
	msg->id = addr + 0x200;
	msg->data[0] = 0x01;
	msg->data[1] = 0x20;
	msg->data[2] = 0x0C;
	msg->data[3] = 0x03;
	msg->data[4] = 0x00;
	msg->data[5] = 0x00;
	msg->data[6] = 0x00;
	msg->data[7] = 0x00;
	msg->length = 8;
}
void keya_pdo_speed(can_message_t *msg, CanId addr, Speed s)
{

	if(!((uint32_t)abs(s) <= MOTOR_MAX_SPEED)) {
		u1_printf("keya speed should less than %d, its %ld failed", MOTOR_MAX_SPEED ,s);
	}
	if(s > 1500) s = 1500;
	if(s < -1500 ) s = -1500;
//	assert((uint32_t)abs(s) <= MOTOR_MAX_SPEED);
	Speed target = (int)round((float)s / MOTOR_MAX_SPEED * 10000); // TODO: 速度归一化
//	Speed target = s;
	msg->cs = 0;
	msg->id = addr + 0x200;
	msg->data[0] = 0x01;
	msg->data[1] = 0x20;
	msg->data[2] = 0x0D;
	msg->data[3] = 0x03;
	msg->data[4] = target >> 0 & 0xff;
	msg->data[5] = target >> 8 & 0xff;
	msg->data[6] = target >> 16  & 0xff;
	msg->data[7] = target >> 24 & 0xff;
	msg->length = 8;
}

