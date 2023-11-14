/*
 * can_Remoter.c
 *
 *  Created on: 2023Äê3ÔÂ14ÈÕ
 *      Author: wangyanyu
 */

#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <math.h>

#include "sdk_project_config.h"
#include "errcode.h"
#include "util.h"
#include <can-remoter.h>
#include <log.h>
#include "state-machine.h"

#include "can-mailbox.h"

//TickType_t CanRemoterFrequency;

uint8_t CanRemoterSendExample[5] = {0x81, 0x00, 0x00, 0x00, 0x00};
uint8_t SendExampleLength = 5;

uint8_t SendData[REMOTER_MSG_SEND_MAX_LEN];
uint8_t RecvData[REMOTER_MSG_RECV_MAX_LEN];

const uint32_t CAN_REMOTER_TIMEOUT_MS = 500;

typedef struct {
	Dev_Online online;
	RemoterControl control;
	RemoterState state;
}CAN_Remoter_Eworld;

CAN_Remoter_Eworld CAN_REMOTER_EWORLD;

//'0x81', '0xdf', '0xe0', '0x7f', '0x7f', '0x0'
void can_remoter_callback(flexcan_msgbuff_t *msg)
{
	CAN_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;
	dev_online_update(&ins->online, CAN_REMOTER_TIMEOUT_MS);
	memcpy(ins->state.data, msg->data, REMOTER_MSG_RECV_MAX_LEN);
	if(ins->state.bit.button.bit.estop == true) {
		if(state_machine_get_state() == operate) {
			state_machine_update(estop_enable);
		}
	} else {
		if(state_machine_get_state() == emergency) {
			state_machine_update(estop_disable);
		}
	}
}

int can_remoter_init()
{
	CAN_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;

	dev_online_update(&ins->online, CAN_REMOTER_TIMEOUT_MS);

	return SUCCESS;
}

int can_remoter_send_state()
{
	State state;
	static uint8_t data[REMOTER_MSG_SEND_MAX_LEN] = {0x01, 0x00, 0x00, 0x00, 0x00};
	CAN_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;

	flexcan_data_info_t CAN_REMOTER_MB_INFO =
	{
	        .data_length = REMOTER_MSG_SEND_MAX_LEN,
	        .msg_id_type = FLEXCAN_MSG_ID_STD,
	};

	state = state_machine_get_state();
	data[2] = state & 0xff;

    /* Configure TX message buffer with index TX_MSG_ID and TX_MAILBOX*/
    FLEXCAN_DRV_ConfigTxMb(CAN_REMOTER_CAN_INS, CAN_REMOTER_CAN_TX_MAILBOX, &CAN_REMOTER_MB_INFO, REMOTER_CAN_SEND_ID);

    /* Execute send blocking */
//    FLEXCAN_DRV_Send(CAN_REMOTER_CAN_INS, CAN_REMOTER_CAN_TX_MAILBOX, &CAN_REMOTER_MB_INFO, REMOTER_CAN_SEND_ID, data);
    FLEXCAN_DRV_SendBlocking(CAN_REMOTER_CAN_INS, CAN_REMOTER_CAN_TX_MAILBOX, &CAN_REMOTER_MB_INFO, REMOTER_CAN_SEND_ID, data, REMOTER_CAN_SEND_BLOCK_TIMEOUT);

    dev_online_check(&ins->online, CAN_REMOTER_TIMEOUT_MS);

    log_printf("State machine switch to %d\n", state);
}

void can_remoter_update()
{
	static uint8_t data[REMOTER_MSG_SEND_MAX_LEN] = {0x01, 0x00, 0x00, 0x00, 0x00};
	CAN_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;

	flexcan_data_info_t CAN_REMOTER_MB_INFO =
	{
	        .data_length = REMOTER_MSG_SEND_MAX_LEN,
	        .msg_id_type = FLEXCAN_MSG_ID_STD,
	};

    /* Configure TX message buffer with index TX_MSG_ID and TX_MAILBOX*/
    FLEXCAN_DRV_ConfigTxMb(CAN_REMOTER_CAN_INS, CAN_REMOTER_CAN_TX_MAILBOX, &CAN_REMOTER_MB_INFO, REMOTER_CAN_SEND_ID);

    /* Execute send blocking */
//    FLEXCAN_DRV_Send(CAN_REMOTER_CAN_INS, CAN_REMOTER_CAN_TX_MAILBOX, &CAN_REMOTER_MB_INFO, REMOTER_CAN_SEND_ID, data);
    FLEXCAN_DRV_SendBlocking(CAN_REMOTER_CAN_INS, CAN_REMOTER_CAN_TX_MAILBOX, &CAN_REMOTER_MB_INFO, REMOTER_CAN_SEND_ID, data, REMOTER_CAN_SEND_BLOCK_TIMEOUT);

    if(false == dev_online_check(&ins->online, CAN_REMOTER_TIMEOUT_MS)) {
    	if(establish != state_machine_get_state()) {
    		state_machine_update(remoter_offline);
    	}
    }
}


void can_remoter_get_arg(uint8_t *speed, uint8_t *angle)
{
	CAN_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;
	*speed = ins->state.bit.rocke_left;
	*angle = ins->state.bit.rocke_right;
}

void print_senddata(const uint8_t data[], size_t length)
{
	RemoterControl *control;
	assert(data != NULL);
	assert(length == REMOTER_MSG_SEND_MAX_LEN);
	control = (RemoterControl *)data;
	log_printf("addr: %d, state: %d, speed: %d, power: %d, estop: %d\n",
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
//	log_printf("addr size %d\n", s);
	size_t s = (size_t)((size_t)&(state.bit.button) - (size_t)&(state.bit.addr));
	log_printf("addr size %d\n", s);
	s = (size_t)((size_t)&(state.bit.rocke_left) - (size_t)&(state.bit.button));
	log_printf("button size %d\n", s);
	s = (size_t)((size_t)&(state.bit.rocke_right) - (size_t)&(state.bit.rocke_left));
	log_printf("rocke_left size %d\n", s);
	s = (size_t)((size_t)&(state.bit.r_switch) - (size_t)&(state.bit.rocke_right));
	log_printf("rocke_right size %d\n", s);
	s = (size_t)((size_t)((&state)+1) - (size_t)&(state.bit.r_switch));
	log_printf("rocke_right size %d\n", s);
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	state.bit.addr = 0xff;
	log_printf("\nset addr 0xff\n");
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset start 0x01\n");
	state.bit.button.bit.start = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset straight 0x01\n");
	state.bit.button.bit.straight = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset shift 0x01\n");
	state.bit.button.bit.shift = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset spin 0x01\n");
	state.bit.button.bit.spin = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset reset 0x01\n");
	state.bit.button.bit.reset = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset estop 0x01\n");
	state.bit.button.bit.estop = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset A 0x01\n");
	state.bit.button.bit.A = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset B 0x01\n");
	state.bit.button.bit.B = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset mini_turn 0x01\n");
	state.bit.button.bit.mini_turn = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset C 0x01\n");
	state.bit.button.bit.C = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset D 0x01\n");
	state.bit.button.bit.D = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset backup 0x01\n");
	state.bit.button.bit.backup = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset unused 0x01\n");
	state.bit.button.bit.unused = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset rocke_left 0xff\n");
	state.bit.rocke_left = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\nset rocke_right 0xff\n");
	state.bit.rocke_right = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	log_printf("\nset r_switch 0xff\n");
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	state.bit.r_switch.data = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);
}

void print_recv_data(const uint8_t data[], size_t length)
{
	RemoterState *state;
	assert(data != NULL);
	assert(length == REMOTER_MSG_RECV_MAX_LEN);
	state = (RemoterState *)data;


	log_printf("\r\nrock remoter data unpack. addr: %d,\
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
