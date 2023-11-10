/*
 * state_machine.c
 *
 *  Created on: 2023Äê11ÔÂ7ÈÕ
 *      Author: wangyanyu
 */
#include <assert.h>
#include <stdint.h>
#include "sdk_project_config.h"
#include "can-remoter.h"
#include "uart.h"
#include <state-machine.h>

#if 1
static void test_dev_online(void *arg);
static void test_dev_offline(void *arg);
static void test_motor_charge(void *arg);
static void test_speed_up(void *arg);
static void test_dev_fault(void *arg);
static void test_emergency(void *arg);
static void test_reset(void *arg);
#endif

static StateMachine STATTE_MACHINE;
const static StateTransForm STATE_MACHINE_TARNS_FROM[STATE_MACHINE_TRANS_CNT] = {
		{start, self_check, establish, can_remoter_send_state, NULL},
		{establish, dev_online, halt, can_remoter_send_state, NULL},
		{halt, motor_charge, operate, can_remoter_send_state, NULL},
		{operate, dev_fault, fault, can_remoter_send_state, NULL},
		{operate, remoter_offline, halt, can_remoter_send_state, NULL},
		{fault, reset, halt, can_remoter_send_state, NULL},
		{operate, estop_enable, emergency, can_remoter_send_state, NULL},
};

static StateTransForm* state_machine_find_trans(StateMachine* sm,  const EventID evt)
{
  int i;
  for (i = 0; i < sm->trans_cnt; i++) {
    if ((sm->form[i].cur == sm->state) && (sm->form[i].event_id == evt)) {
      return &sm->form[i];
    }
  }
  return NULL;
}

static void state_machine_struct_init(StateMachine* sm,  const StateTransForm from[], uint8_t from_cnt)
{
	assert(sm != NULL);
	assert(from != NULL);

	sm->form = from;
	sm->trans_cnt = STATE_MACHINE_TRANS_CNT;
	sm->state = start;
}

static void state_machine_struct_update(StateMachine* sm,  const EventID evt)
{
	StateTransForm *trans;
	Action action;
	void *arg;
	trans = state_machine_find_trans(sm, evt);
	if(trans == NULL) {
		return;
	}
	sm->state = trans->next;
	action = trans->action;
	arg = trans->arg;
	if(action == NULL) {
		return;
	}
	action(arg);
}

void state_machine_init()
{
	state_machine_struct_init(&STATTE_MACHINE, STATE_MACHINE_TARNS_FROM, STATE_MACHINE_TRANS_CNT);
}
void state_machine_device_monitor()
{
	if(state_machine_get_state() != start) {

	}
}
void state_machine_update(const EventID evt)
{
	state_machine_struct_update(&STATTE_MACHINE, evt);
}

State state_machine_get_state()
{
	return STATTE_MACHINE.state;
}

#if 1
static void test_dev_online(void *arg)
{
	return;
}
static void test_dev_offline(void *arg)
{
	return;
}
static void test_motor_charge(void *arg)
{

}
static void test_speed_up(void *arg)
{

}
static void test_dev_fault(void *arg)
{
	return;
}
static void test_emergency(void *arg)
{
	return;
}
static void test_reset(void *arg)
{
	return;
}
#endif
