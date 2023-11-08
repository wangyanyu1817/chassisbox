/*
 * state_machine.h
 *
 *  Created on: 2023Äê11ÔÂ7ÈÕ
 *      Author: wangyanyu
 */

#ifndef INCLUDE_STATE_MACHINE_H_
#define INCLUDE_STATE_MACHINE_H_

typedef enum {
	start,
	establish = 1, // device communication establish
//	charge, // motor charging complete
	operate,
	halt,
	fault,
}State;

typedef enum {
	dev_online = 1,
	motor_charge,
	speed_up,
	dev_offline, // device communication time out
	dev_fault, // device report fault code
	emergency, // emergency input, such as button or remoter signal
	reset,
//	wakeup, // wakeup from sleep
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

#define STATE_MACHINE_TRANS_CNT (5U)

#endif /* INCLUDE_STATE_MACHINE_H_ */
