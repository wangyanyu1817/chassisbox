/*
 * can_Remoter.c
 *
 *  Created on: 2023Äê3ÔÂ14ÈÕ
 *      Author: wangyanyu
 */

#include <stdint.h>
#include <assert.h>
#include <log.h>
#include <string.h>
#include <math.h>

#include "sdk_project_config.h"
#include "errcode.h"
#include "util.h"
#include <uart-remoter.h>
#include "state-machine.h"

#include "can-mailbox.h"

static uint8_t SendData[REMOTER_MSG_SEND_MAX_LEN];
//static uint8_t RecvData[REMOTER_MSG_RECV_MAX_LEN];
static uint8_t recv_data;

static const uint32_t UART_REMOTER_TIMEOUT_MS = 500;

typedef struct {
	Dev_Online online;
	RemoterControl control;
	RemoterState state;
}UART_Remoter_Eworld;

static UART_Remoter_Eworld CAN_REMOTER_EWORLD;

static bool uart_remoter_init_flag = false;

static uint8_t rxBuffer[UART_REMOTER_RX_BUFFER_SIZE];   /* Circular buffer for Rx */
static RingQueue ring = {
		.head = 0,
		.length = 0,
		.size = UART_REMOTER_RX_BUFFER_SIZE,
		.array = rxBuffer,
};
//		0,
//		0,
//		UART_REMOTER_RX_BUFFER_SIZE,
//		{
//			0,0,0,0,0,0,
//			0,0,0,0,0,0,
//			0,0,0,0,0,0,
//			0,0,0,0,0,0,
//			0,0,0,0,0,0,
//		}
//};

int uart_remoter_init()
{
	status_t status;
	UART_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;
//	INT_SYS_SetPriority(LPUART1_RxTx_IRQn,configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY);
	status = LPUART_DRV_Init(INST_LPUART_1, &lpUartState0, &lpuart_0_InitConfig0);

	LPUART_DRV_InstallRxCallback(UART_REMOTER_INS, uart_remoter_callback, (void *)&ring);
	LPUART_DRV_ReceiveData(UART_REMOTER_INS, &recv_data, 1U);

	dev_online_update(&ins->online, REMOTER_CONFIG_ONLINE_TIMEOUT);

	return SUCCESS;
}

void uart_remoter_callback(void *driverState, uart_event_t event, void *userData)
{
	RingQueue *rq;
    rq = (RingQueue *) userData;

    (void)driverState;

    if (event == UART_EVENT_RX_FULL)
    {

        /* Set new RX buffer */
//        LPUART_DRV_SetRxBuffer(&UART_REMOTER_INS, &(rxBuffer[(rq->head + rq->length) % rq->size]), 1UL);
    	ring_queue_write(rq, &recv_data, 1UL);

    	LPUART_DRV_ReceiveData(UART_REMOTER_INS, &recv_data, 1U);
    }
}
void uart_remoter_rx_handle()
{
	UART_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;
	int recv_len;
	uint8_t head[2] = {0xaa, 0x55};
	// recv ctrl
//	LPUART_DRV_ReceiveDataBlocking(UART_REMOTER_INS, ins->state.data, REMOTER_MSG_RECV_MAX_LEN, REMOTER_UART_RECV_BLOCK_TIMEOUT);
//	memcpy(&ins->state.data, test_recv_data, REMOTER_MSG_RECV_MAX_LEN);
	recv_len = ring_queue_read(&ring, head, 2, ins->state.data, REMOTER_MSG_RECV_MAX_LEN);
	if(recv_len != REMOTER_MSG_RECV_MAX_LEN){
		return;
	}
	log_printf("uart remoter recv: %d\r\n", recv_len);
	if(do_crc(ins->state.data, REMOTER_MSG_RECV_MAX_LEN) == 0) {
		dev_online_update(&ins->online, REMOTER_CONFIG_ONLINE_TIMEOUT);
	}
    if(false == dev_online_check(&ins->online, REMOTER_CONFIG_ONLINE_TIMEOUT)) {
//    	if(operate == state_machine_get_state() || emergency == state_machine_get_state()) {
    		state_machine_update(remoter_offline);
//    	}
    }
	if(ins->state.bit.button.bit.estop == true) {
		if(state_machine_get_state() == operate) {
			state_machine_update(estop_enable);
		}
	} else {
		if(state_machine_get_state() == emergency) {
			state_machine_update(estop_disable);
		}
	}
//	log_printf(" ")
//	print_senddata(&ins->control.bit, REMOTER_MSG_SEND_MAX_LEN);
	print_recv_data(&ins->state.bit,REMOTER_MSG_RECV_MAX_LEN);
//	test_union_mmap();
}
void uart_remoter_update()
{
	uint8_t data[REMOTER_MSG_SEND_MAX_LEN] = {0xaa, 0x55, 0x01, 0x00, 0x00, 0x00, 0x00, 0x20, 0xcf};
	uint8_t test_recv_data[REMOTER_MSG_RECV_MAX_LEN] = {0xaa, 0x55, 0x81, 0xff, 0xe0, 0x7f, 0x7f, 0x66, 0x63, 0xe, };

	UART_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;
	if(uart_remoter_init_flag == false) {
		uart_remoter_init();
		uart_remoter_init_flag = true;
	}
	// send state
//	LPUART_DRV_SendDataBlocking(UART_REMOTER_INS, ins->control.data, REMOTER_MSG_SEND_MAX_LEN, REMOTER_UART_SEND_BLOCK_TIMEOUT);
	LPUART_DRV_SendDataBlocking(UART_REMOTER_INS, data, REMOTER_MSG_SEND_MAX_LEN, REMOTER_UART_SEND_BLOCK_TIMEOUT);
//	OSIF_TimeDelay(40);

}

void uart_remoter_get_arg(uint8_t *speed, uint8_t *angle)
{
	UART_Remoter_Eworld * ins = &CAN_REMOTER_EWORLD;
	*speed = ins->state.bit.rocke_left;
	*angle = ins->state.bit.rocke_right;
}

static void print_senddata(const uint8_t data[], size_t length)
{
	RemoterControl *control;
	assert(data != NULL);
	assert(length == REMOTER_MSG_SEND_MAX_LEN);
	control = (RemoterControl *)data;
	log_printf("uart remoter addr: %d, state: %d, speed: %d, \npower: %d, estop: %d\n",
			control->bit.addr,
			control->bit.state,
			control->bit.speed,
			control->bit.power,
			control->bit.estop);
}


static void test_union_mmap()
{
//	uint8_t data[] = {0x81, 0xdf, 0xe0, 0x7f, 0x7f, 0x0};
//	print_recv_data(data, 6);
	RemoterState state;
//	size_t s = (size_t)((size_t)&(state.bit.addr) - (size_t)&(state.bit));
//	log_printf("addr size %d\n", s);
	size_t s = (size_t)((size_t)&(state.bit.button) - (size_t)&(state.bit.addr));
	log_printf("addr size %d\r\n", s);
	s = (size_t)((size_t)&(state.bit.rocke_left) - (size_t)&(state.bit.button));
	log_printf("button size %d\r\n", s);
	s = (size_t)((size_t)&(state.bit.rocke_right) - (size_t)&(state.bit.rocke_left));
	log_printf("rocke_left size %d\r\n", s);
	s = (size_t)((size_t)&(state.bit.r_switch) - (size_t)&(state.bit.rocke_right));
	log_printf("rocke_right size %d\r\n", s);
	s = (size_t)((size_t)((&state)+1) - (size_t)&(state.bit.r_switch));
	log_printf("rocke_right size %d\r\n", s);
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	state.bit.addr = 0xff;
	log_printf("\r\nset addr 0xff\n");
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset start 0x01\n");
	state.bit.button.bit.start = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset straight 0x01\n");
	state.bit.button.bit.straight = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset shift 0x01\n");
	state.bit.button.bit.shift = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset spin 0x01\n");
	state.bit.button.bit.spin = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset reset 0x01\n");
	state.bit.button.bit.reset = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset estop 0x01\n");
	state.bit.button.bit.estop = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset A 0x01\n");
	state.bit.button.bit.A = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset B 0x01\n");
	state.bit.button.bit.B = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset mini_turn 0x01\n");
	state.bit.button.bit.mini_turn = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset C 0x01\n");
	state.bit.button.bit.C = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset D 0x01\n");
	state.bit.button.bit.D = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset backup 0x01\n");
	state.bit.button.bit.backup = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset unused 0x01\n");
	state.bit.button.bit.unused = 0x01;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset rocke_left 0xff\n");
	state.bit.rocke_left = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	log_printf("\r\nset rocke_right 0xff\n");
	state.bit.rocke_right = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	log_printf("\r\nset r_switch 0xff\n");
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);

	state.bit.r_switch.data = 0xff;
	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state.data[i]);
	}
	memset(state.data, 0, REMOTER_MSG_RECV_MAX_LEN);
}

static void print_recv_data(const uint8_t data[], size_t length)
{
	RemoterState *state;
	assert(data != NULL);
	assert(length == REMOTER_MSG_RECV_MAX_LEN);
	state = (RemoterState *)data;

	for(size_t i = 0; i < REMOTER_MSG_RECV_MAX_LEN; i++) {
		log_printf("0x%x ",state->data[i]);
	}
	log_printf("\r\nrock remoter data unpack. \
			\r\naddr: %d,\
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
			\r\n",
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
