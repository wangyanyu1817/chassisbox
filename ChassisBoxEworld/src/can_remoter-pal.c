/*
 * can_Remoter.c
 *
 *  Created on: 2023年3月14日
 *      Author: wangyanyu
 */

#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <math.h>

#include "sdk_project_config.h"
#include "errcode.h"
#include "util.h"
#include "canbus.h"

#include "can_remoter.h"
#include "uart.h"

TickType_t CanRemoterFrequency;

uint8_t CanRemoterSendExample[5] = {0x81, 0x00, 0x00, 0x00, 0x00};
uint8_t SendExampleLength = 5;

uint8_t SendData[REMOTER_MSG_SEND_MAX_LEN];
uint8_t RecvData[REMOTER_MSG_RECV_MAX_LEN];
RemoterControl remoter_control;
RemoterState remoter_state;

void print_senddata(const uint8_t data[], size_t length)
{
	RemoterControl *control;
	assert(data != NULL);
	assert(length == REMOTER_MSG_SEND_MAX_LEN);
	control = (RemoterControl *)data;
	u1_printf("addr: %d, state: %d, speed: %d, power: %d, estop: %d\n",
			control->bit.addr,
			control->bit.state,
			control->bit.speed,
			control->bit.power,
			control->bit.estop);
}


void test_union_mmap()
{
//	uint8_t data[] = {0x81, 0xdf, 0xe0, 0x7f, 0x7f, 0x0};
//	print_recv_data(data, 6);
	RemoterState state;
//	size_t s = (size_t)((size_t)&(state.bit.addr) - (size_t)&(state.bit));
//	u1_printf("addr size %d\n", s);
	size_t s = (size_t)((size_t)&(state.bit.button) - (size_t)&(state.bit.addr));
	u1_printf("addr size %d\n", s);
	s = (size_t)((size_t)&(state.bit.rocke_left) - (size_t)&(state.bit.button));
	u1_printf("button size %d\n", s);
	s = (size_t)((size_t)&(state.bit.rocke_right) - (size_t)&(state.bit.rocke_left));
	u1_printf("rocke_left size %d\n", s);
	s = (size_t)((size_t)&(state.bit.r_switch) - (size_t)&(state.bit.rocke_right));
	u1_printf("rocke_right size %d\n", s);
	s = (size_t)((size_t)((&state)+1) - (size_t)&(state.bit.r_switch));
	u1_printf("rocke_right size %d\n", s);
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	state.bit.addr = 0xff;
	u1_printf("\nset addr 0xff\n");
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset start 0x01\n");
	state.bit.button.bit.start = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset straight 0x01\n");
	state.bit.button.bit.straight = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset shift 0x01\n");
	state.bit.button.bit.shift = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset spin 0x01\n");
	state.bit.button.bit.spin = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset reset 0x01\n");
	state.bit.button.bit.reset = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset estop 0x01\n");
	state.bit.button.bit.estop = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset A 0x01\n");
	state.bit.button.bit.A = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset B 0x01\n");
	state.bit.button.bit.B = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset mini_turn 0x01\n");
	state.bit.button.bit.mini_turn = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset C 0x01\n");
	state.bit.button.bit.C = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset D 0x01\n");
	state.bit.button.bit.D = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset backup 0x01\n");
	state.bit.button.bit.backup = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset unused 0x01\n");
	state.bit.button.bit.unused = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset rocke_left 0xff\n");
	state.bit.rocke_left = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	u1_printf("\nset rocke_right 0xff\n");
	state.bit.rocke_right = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	u1_printf("\nset r_switch 0xff\n");
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	state.bit.r_switch.data = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		u1_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);
}

void print_recv_data(const uint8_t data[], size_t length)
{
	RemoterState *state;
	assert(data != NULL);
	assert(length == REMOTER_MSG_RECV_MAX_LEN);
	state = (RemoterState *)data;


	u1_printf("\r\nrock remoter data unpack. addr: %d,\
			\r\nstart: %d,\
			\r\nstraight: %d,\
			\r\nshift: %d,\
			\r\nspin: %d,\
			\r\nreset: %d,\
			\r\nestop: %d,\
			\r\nA: %d,\
			\r\nB: %d,\
			\r\nmini_turn: %d\
			\r\nC: %d,\
			\r\nD: %d,\
			\r\nbackup: %d,\
			\r\nrocke_left: %d,\
			\r\nrocke_right: %d,\
			\r\nspeed: %d,\
			\r\nmult_fun: %d,\
			\r\nslant: %d,\
			",
			state->bit.addr,
			state->bit.button.bit.start,
			state->bit.button.bit.straight,
			state->bit.button.bit.shift,
			state->bit.button.bit.spin,
			state->bit.button.bit.reset,
			state->bit.button.bit.estop,
			state->bit.button.bit.A,
			state->bit.button.bit.B,
			state->bit.button.bit.mini_turn,
			state->bit.button.bit.C,
			state->bit.button.bit.D,
			state->bit.button.bit.backup,
			state->bit.rocke_left,
			state->bit.rocke_right,
			state->bit.r_switch.bit.speed,
			state->bit.r_switch.bit.mult_fun,
			state->bit.r_switch.bit.slant);
}
//'0x81', '0xdf', '0xe0', '0x7f', '0x7f', '0x0'
// TODO: 调用回调函数存在延时大致2S，遥控接收没有明显延时
void can_remoter_callback( can_message_t *msg )
{
	size_t offset;
	int32_t *speed;
	RemoterState *state;
	state = (RemoterState *)(msg->data);
	memcpy(remoter_state.data, msg->data, REMOTER_MSG_RECV_MAX_LEN);
//	u1_printf("speed %d", state->bit.rocke_left);
//	u1_printf("angle %d", state->bit.rocke_right);

	u1_printf("speed %d", remoter_state.bit.rocke_left);
	u1_printf("angle %d", remoter_state.bit.rocke_right);

//	assert(msg->length > 4);
//	offset = msg->id - REMOTER_MOTOR_CAN_ID_BASE;
//	speed = (int32_t *)(msg->data);
//
//	status_t s = keya_send_speed(offset, *speed);
//	if(s != STATUS_SUCCESS) {
//		u1_printf("can remoter recv and set speed failed. status 0x%x \r\n", s);
//	}

//	u1_printf("cs: 0x%x id: %d len: %d data: [", msg->cs, msg->id, msg->length);
//	for(size_t i = 0; i < msg->length; i++) {
//		u1_printf("0x%x ",msg->data[i]);
//	}
//	u1_printf("]");
//	print_recv_data(msg->data, msg->length);

}

Result_t can_remoter_init()
{
	Result_t xResult;
	status_t status;

	xResult = REMOTER_CAN_SUBSCRIBE(REMOTER_CAN_RECV_ID, can_remoter_callback);
	u1_printf("can remoter subscribe id 0x%x\n", REMOTER_CAN_RECV_ID);
	if(xResult != SUCCESS) {
		u1_printf("can Remoter subscribe 0x%x failed, %d", REMOTER_CAN_RECV_ID, xResult);
		return xResult;
	}
	test_union_mmap();
}
void can_remoter_get_arg(uint8_t *speed, uint8_t *angle)
{
	*speed = remoter_state.bit.rocke_left;
	*angle = remoter_state.bit.rocke_right;
}
void can_remoter_handle_task( void *pvParameters )
{
	(void) pvParameters;
//	TickType_t CanRemoterLastWakeTime;
	Result_t xResult;
	status_t status;
	can_message_t remoter_send_data = {
			.data = {0x01, 0x00, 0x00, 0x00, 0x00},
			.length = SendExampleLength,
			.id = REMOTER_CAN_SEND_ID
	};

	xResult = REMOTER_CAN_SUBSCRIBE(REMOTER_CAN_RECV_ID, can_remoter_callback);
	if(xResult != SUCCESS) {
		u1_printf("can Remoter subscribe 0x%x failed, %d", REMOTER_CAN_RECV_ID, xResult);
	} else {
		u1_printf("can remoter subscribe id 0x%x\n", REMOTER_CAN_RECV_ID);
	}
	test_union_mmap();
//	CanRemoterFrequency = pdMS_TO_TICKS(REMOTER_CAN_SEND_ANGLE_INTER);

	while(1)
	{
		status = CAN_SendBlocking(&REMOTER_CAN_INS, REMOTER_CAN_SEND_MAILBOX, &remoter_send_data, REMOTER_CAN_SEND_BLOCK_TIMEOUT);
		if(status != STATUS_SUCCESS) {
			u1_printf("can Remoter  send control to remoter filed, status = 0x%x", status);
		} else {
//			u1_printf("can remoter send 0x%x", remoter_send_data.id);
		}

		PINS_DRV_TogglePins(PTD, 1 << 16);
		vTaskDelay((TickType_t)REMOTER_CAN_SEND_ANGLE_INTER);
//		vTaskDelayUntil(&CanRemoterLastWakeTime, CanRemoterFrequency);
	}
}
