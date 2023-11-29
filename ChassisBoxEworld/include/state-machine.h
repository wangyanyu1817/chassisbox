/*
 * state_machine.h
 *
 *  Created on: 2023Äê11ÔÂ7ÈÕ
 *      Author: wangyanyu
 */

#ifndef INCLUDE_STATE_MACHINE_H_
#define INCLUDE_STATE_MACHINE_H_

typedef enum {
	start = 1,
	dispercharge,
	charge, // motor charge
	establish, // device communication establish
	halt,
	operate,
	fault,
	emergency, // emergency input, such as button or remoter signal
}State;

typedef enum {
	self_check_ok = 1,
	motor_percharged,
	motor_charged,
	dev_online,
	speed_up,
	remoter_offline,
//	remoter_online,
	dev_offline, // device communication time out
	dev_fault, // device report fault code
	reset,
	estop_enable,
	estop_disable,
}EventID;

typedef void (*Action)(void *arg);

typedef struct {
	State cur;
	EventID event_id;
	State next;
	Action action;
	void *arg;
}StateTransForm;

typedef struct {
	State state;
	uint8_t trans_cnt; // 255 max
	StateTransForm *form;
}StateMachine;

#define STATE_MACHINE_TRANS_CNT (15U)

#define STATE_MACHINE_DEVICE_MONITOR_INTERVAL (10) //ms

void state_machine_init();
State state_machine_get_state();
void state_machine_update(const EventID evt);
void state_machine_dev_online_check();

static void reset_handle();
static void default_handle();
static void self_check_ok_handle();
//static void motor_charged_handle();

#endif /* INCLUDE_STATE_MACHINE_H_ */
