/*
 * drv_keya_1t1.c
 *
 *  Created on: 2023年2月10日
 *      Author: wangyanyu
 */
#include <log.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "math.h"
#include "assert.h"
#include "sdk_project_config.h"
#include "errcode.h"
#include "util.h"
#include "state-machine.h"
#include "drv-keya-1t1.h"
#include "can-mailbox.h"



char KEYANAME[] = "keya motor";
uint8_t MOTORADDR[MOTOR_CNT]; // 默认地址是序号+1，如果其他地址保存到这个变量中
KeYaState MOTORKEYA[MOTOR_CNT];
uint32_t KEYA_CAN_SEND_BLOCK_TIMEOUT = KEYA_1T1_MOTOR_CAN_TX_TIMEOUT;
uint32_t KEYA_DEV_TIMEOUT_MS = MOTOR_DEV_TIMEOUT;
static bool keya_init_flag = false;

uint8_t can_msg_data[8] = {0x0c, 0x01, 0x00, 0x00};
flexcan_data_info_t can_msg_data_info =
{
        .msg_id_type = FLEXCAN_MSG_ID_STD,
};
uint32_t can_msg_id;

Dev_Online CHARGE_STATE_MACHINE;
Dev_Online DISPRECHARGE_STATE_MACHINE;

static inline int yeka_check_can_arg(uint32_t* id, uint8_t data[], uint32_t *data_len)
{
	int result = 1;
	if(id == NULL) {
		result = 0;
	} else if(data == NULL) {
		result = 0;
	} else if( data_len == NULL) {
		result = 0;
	}
	return result;
}
static inline status_t yeka_send_can()
{
	status_t status;
	/* Configure TX message buffer with index TX_MSG_ID and TX_MAILBOX*/
    FLEXCAN_DRV_ConfigTxMb(KEYA_1T1_MOTOR_CAN_INS, KEYA_1T1_MOTOR_CAN_TX_MAILBOX, &can_msg_data_info, can_msg_id);
    /* Execute send non-blocking */
    status = FLEXCAN_DRV_SendBlocking(KEYA_1T1_MOTOR_CAN_INS, KEYA_1T1_MOTOR_CAN_TX_MAILBOX, &can_msg_data_info, can_msg_id, can_msg_data, KEYA_1T1_MOTOR_CAN_TX_TIMEOUT);
    return status;
}

int keya_init()
{
	Result_t result = SUCCESS;

	for(size_t i = 0; i < MOTOR_CNT; i++) {
		MOTORKEYA[i].addr = i + 1; // TODO: 改地址
		MOTORKEYA[i].state = Installing;
	}
	keya_init_flag = true;
	return result;
}

void keya_start()
{
//	for(size_t i = 0; i < MOTOR_CNT; i++) {
//		MOTORKEYA[i].state = preCharge;
//
//	}
//	keya_poweroff();
//	OSIF_TimeDelay(5000);
//	keya_poweron();
	log_printf("keya motor start \r\n");
	precharge_driver();
	dev_online_update(&CHARGE_STATE_MACHINE, KAYA_1T1_MOTOR_PERCHARGE_TIME);
}

int keya_send_speed_once(size_t i, Speed speed)
{
	status_t status;

	keya_pdo_speed(speed,  MOTORKEYA[i].addr, &can_msg_id, can_msg_data, &can_msg_data_info.data_length);
	status = yeka_send_can();
	return (status == STATUS_SUCCESS) ? SUCCESS : MOTOR_SET_SPEED_FAILED_CODE;
}
void keya_send_speed(uint32_t speed[], uint8_t cnt)
{
	assert(cnt >= MOTOR_CNT);
	for(int i = 0; i < cnt; i++) {
		keya_send_speed_once(i, speed[i]);
	}
}
void keya_get_speed(float speed[], uint8_t cnt)
{
	assert(cnt >= MOTOR_CNT);
	for(size_t i = 0; i < MOTOR_CNT; i++) {
		speed[i] = MOTORKEYA[i].move.speed;
	}
}

void keya_update()
{
	status_t status;
	KeYaState *instance;
//	for(size_t i = 0; i < MOTOR_CNT; i++) {
//		if(i % 2 == 0){
//			keya_send_speed(i, -500);
//		} else {
//			keya_send_speed(i, 500);
//		}
//	}
	if(keya_init_flag != true) {
		keya_init();
		keya_init_flag = true;
	}
	switch(state_machine_get_state()) {
	case start:
		return;
	case charge:
		if(dev_online_check(&CHARGE_STATE_MACHINE, KAYA_1T1_MOTOR_PERCHARGE_TIME) == false) {
			charge_driver();

			dev_online_update(&DISPRECHARGE_STATE_MACHINE, KAYA_1T1_MOTOR_DISPERCHARGE_TIME);
			state_machine_update(motor_percharged);
		}
		return;
	case dispercharge:
		if(dev_online_check(&DISPRECHARGE_STATE_MACHINE, KAYA_1T1_MOTOR_DISPERCHARGE_TIME) == false) {
			unprecharge_driver();
			state_machine_update(motor_charged);
		}
		return;
	case establish:
		for(uint8_t i = 0; i < MOTOR_CNT; i++) {
			instance = &MOTORKEYA[i];
			if(dev_online_check(&instance->online,MOTOR_DEV_TIMEOUT) == true) {
				continue;
			}
			keya_net_node_start(instance->addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
			yeka_send_can();

			keya_disable(instance->addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
			yeka_send_can();

			keya_enable(instance->addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
			yeka_send_can();

			keya_set_pdo_period(instance->addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
			yeka_send_can();
		}
		return;
//		state_machine_update(dev_online);
//	case fault:
//	case emergency:
//
	default:
		break;
	}

//	for(uint8_t i = 0; i < MOTOR_CNT; i++) {
//		instance = &MOTORKEYA[i];
//		if(false == dev_online_check(&instance->online, KEYA_DEV_TIMEOUT_MS)) {
//			state_machine_update(dev_offline);
//		}
//
//		if(instance->dev.enable == 0 || instance->dev.error != 0){
//			keya_net_node_start(instance->addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
//			yeka_send_can();
//
//			keya_disable(instance->addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
//			yeka_send_can();
//
//			keya_enable(instance->addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
//			yeka_send_can();
//
//			keya_set_pdo_period(instance->addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
//			yeka_send_can();
//
//			state_machine_update(dev_fault);
//		}
//	}
}

void keya_reset()
{
	for(uint8_t i = 0; i < MOTOR_CNT; i++) {
		keya_reset_one(i);
//		MOTORKEYA[i].state = Reset;
	}
}
static void keya_reset_one(size_t i)
{
	keya_stop(i);
	keya_start(i);
}

void keya_stop()
{
	for(uint8_t i = 0; i < MOTOR_CNT; i++) {
		keya_stop_one(i);
	}
}
void keya_stop_one(size_t i)
{

	keya_disable(MOTORKEYA[i].addr, &can_msg_id, can_msg_data, &(can_msg_data_info.data_length));
	yeka_send_can();
	MOTORKEYA[i].dev.enable = 0;
	MOTORKEYA[i].dev.error = 0;
}
bool keya_is_online()
{
	for(uint8_t i = 0; i < MOTOR_CNT; i++) {
		if( dev_online_check(&MOTORKEYA[i].online,MOTOR_DEV_TIMEOUT) == false) {
			return false;
		}
	}
	return true;

}
void keya_get_state(KeYaGetArg req, uint32_t buf[], size_t len) {
	assert(len >= MOTOR_CNT);
	assert(buf != NULL);
	assert(req == Online || req == ArgEnable || req == Error || req == ArgSpeed || req == Current || req == Poi || req == Vol || req == Tem);

	for(size_t i = 0; i < MOTOR_CNT; i++) {
		switch(req){
			case Online: buf[i] = dev_online_check(&MOTORKEYA[i].online, MOTOR_DEV_TIMEOUT); break;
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

KeYaState *CanFindIns(uint16_t addr)
{
	KeYaState *ins;
	for(uint8_t i = 0; i < MOTOR_CNT; i++){
		if(MOTORKEYA[i].addr == addr) {
			ins = &MOTORKEYA[i];
		}
	}
	if(ins == NULL){
		log_printf("unkown can msg");
		return NULL;
	}
//	if(xTimerReset(ins->timer, 10) != pdPASS) {
//		log_printf("keya reset timer failed\n");
////		return;
//	}
	return ins;
}
void motor_keya_1t1_can_callback( flexcan_msgbuff_t *msg )
{
//	log_printf("on motor keya can recv callback\n");
//	log_printf("cs: 0x%x id: %x len: %d data: [", msg->cs, msg->id, msg->length);
//	for(size_t i = 0; i < msg->length; i++) {
//		log_printf("0x%x ",msg->data[i]);
//	}
//	log_printf("]");
//	float tmp = 0.0;
	KeYaState *ins = NULL;
	uint8_t *data = msg->data;

	//查找变量
	if(msg->msgId > KEYA_1T1_MOTOR_HEARTBEAT_CAN_BASE && msg->msgId < (KEYA_1T1_MOTOR_HEARTBEAT_CAN_BASE + MAX_CAN_NODE)) { // 心跳报文
		ins = CanFindIns(msg->msgId - KEYA_1T1_MOTOR_HEARTBEAT_CAN_BASE);
		if(ins == NULL) {
//			log_printf("keya can callback not find id 0x%lx, base id 0x%x\r\n", msg->msgId, KEYA_1T1_MOTOR_HEARTBEAT_CAN_BASE);
			return;
		}
		dev_online_update(&ins->online, KEYA_DEV_TIMEOUT_MS);
	} else if(msg->msgId > KEYA_1T1_MOTOR_DEV_CAN_BASE && msg->msgId < (KEYA_1T1_MOTOR_DEV_CAN_BASE + MAX_CAN_NODE)) { // 设备报文，包括错误码，使能标志，电压
		ins = CanFindIns(msg->msgId - KEYA_1T1_MOTOR_DEV_CAN_BASE);
		if(ins == NULL) {
//			log_printf("keya can callback not find id 0x%lx, base id 0x%x\r\n", msg->msgId, KEYA_1T1_MOTOR_DEV_CAN_BASE);
			return;
		}
		KeYaDev *dev = &ins->dev;
		dev->error = (uint16_t) (data[1] << 8) | (data[0] & 0xfe);
		dev->enable = (data[0] & 0x01) != 0 ? 0 : 1;
		dev->vol = (data[5] << 8) | data[4];
		dev->tem = data[6];
		dev_online_update(&ins->online, KEYA_DEV_TIMEOUT_MS);

	} else if(msg->msgId > KEYA_1T1_MOTOR_MOVE_CAN_BASE && msg->msgId < (KEYA_1T1_MOTOR_MOVE_CAN_BASE + MAX_CAN_NODE)) { // 运动报文，包括速度、电流、脉冲
		ins = CanFindIns(msg->msgId - KEYA_1T1_MOTOR_MOVE_CAN_BASE);
		if(ins == NULL) {
//			log_printf("keya can callback not find id 0x%lx, base id 0x%x\r\n", msg->msgId, KEYA_1T1_MOTOR_MOVE_CAN_BASE);
			return;
		}
		KeYaMove *move = &ins->move;
		move->speed = data[1] << 8 | data[0];
		move->current = data[3] << 8 | data[2];
		move->poi = data[7] << 24 | data[6] << 16 | data[5] << 8 | data[4];

		dev_online_update(&ins->online, KEYA_DEV_TIMEOUT_MS);
	} else if(msg->msgId > KEYA_1T1_MOTOR_DEV_CAN_SDO_ACK_BASE && msg->msgId < (KEYA_1T1_MOTOR_DEV_CAN_SDO_ACK_BASE + MAX_CAN_NODE)) { // sdo 应答
		ins = CanFindIns(msg->msgId - KEYA_1T1_MOTOR_DEV_CAN_SDO_ACK_BASE);
		if(ins == NULL) {
//			log_printf("keya can callback not find id 0x%lx, base id 0x%x\r\n", msg->msgId, KEYA_1T1_MOTOR_DEV_CAN_SDO_ACK_BASE);
			return;
		}
		if(msg->data[0] == 0x60) {
//			log_printf(" sdo ack SUCCESS,obj: 0x%x%x\r\n", msg->data[2], msg->data[1]);
		} else if (msg->data[0] == 0x80) {
//			log_printf(" sdo ack failed. cs: 0x%lx id: %lx len: %d data: [", msg->cs, msg->msgId, msg->dataLen);
//			for(size_t i = 0; i < msg->dataLen; i++) {
//				log_printf("0x%x ",msg->data[i]);
//			}
		} else {
//			log_printf("unknown sdo ack result cs: 0x%lx id: %lx len: %d data: [", msg->cs, msg->msgId, msg->dataLen);
//			for(size_t i = 0; i < msg->dataLen; i++) {
//				log_printf("0x%x ",msg->data[i]);
//			}
		}
		dev_online_update(&ins->online, KEYA_DEV_TIMEOUT_MS);
	} else if(msg->msgId > KEYA_1T1_MOTOR_UNUSE_CAN_BASE && msg->msgId < (KEYA_1T1_MOTOR_UNUSE_CAN_BASE + MAX_CAN_NODE)) { // 不需要处理

	} else {
//		log_printf("unknown id. 0x%lx\r\n", msg->msgId);
	}

}

static void keya_set_pdo_period(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len)
{
	assert(yeka_check_can_arg(id, data, data_len) != 0);
	*id = dev_id + 0x600;
	*data_len = 8;
	data[0] = 0x2B;
	data[1] = 0x00;
	data[2] = 0x18;
	data[3] = 0x05;
	data[4] = 0x28;
	data[5] = 0x00;
	data[6] = 0x00;
	data[7] = 0x00;

}
static void keya_net_node_start(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len)
{
	*data_len = 2;
	*id = 0x00;
	data[0] = 0x01;
	data[1] = dev_id;
}
static void keya_enable(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len)
{
	assert(yeka_check_can_arg(id, data, data_len) != 0);
	*id = dev_id + 0x200;
	*data_len = 8;
	data[0] = 0x01;
	data[1] = 0x20;
	data[2] = 0x0D;
	data[3] = 0x03;
	data[4] = 0x00;
	data[5] = 0x00;
	data[6] = 0x00;
	data[7] = 0x00;
}
static void keya_disable(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len)
{
	assert(yeka_check_can_arg(id, data, data_len) != 0);
	*id = dev_id + 0x200;
	*data_len = 8;
	data[0] = 0x01;
	data[1] = 0x20;
	data[2] = 0x0C;
	data[3] = 0x03;
	data[4] = 0x00;
	data[5] = 0x00;
	data[6] = 0x00;
	data[7] = 0x00;
}
static void keya_pdo_speed(Speed s, uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len)
{

	if(!((uint32_t)abs(s) <= MOTOR_MAX_SPEED)) {
		log_printf("keya speed should less than %d, its %ld failed", MOTOR_MAX_SPEED ,s);
	}
	if(s > 1500) s = 1500;
	if(s < -1500 ) s = -1500;
//	assert((uint32_t)abs(s) <= MOTOR_MAX_SPEED);
	Speed target = (int)round((float)s / MOTOR_MAX_SPEED * 10000); // TODO: 速度归一化
//	Speed target = s;
	assert(yeka_check_can_arg(id, data, data_len) != 0);
	*id = dev_id + 0x200;
	*data_len = 8;
	data[0] = 0x01;
	data[1] = 0x20;
	data[2] = 0x0D;
	data[3] = 0x03;
	data[4] = target >> 0 & 0xff;
	data[5] = target >> 8 & 0xff;
	data[6] = target >> 16  & 0xff;
	data[7] = target >> 24 & 0xff;
}

