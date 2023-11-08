/*
 * state_machine.c
 *
 *  Created on: 2023Äê11ÔÂ7ÈÕ
 *      Author: wangyanyu
 */

#include "sdk_project_config.h"
#include "state_machine.h"
#include "uart.h"

static void test_dev_online(void *arg);
static void test_dev_offline(void *arg);
static void test_motor_charge(void *arg);
static void test_speed_up(void *arg);
static void test_dev_fault(void *arg);
static void test_emergency(void *arg);
static void test_reset(void *arg);

static StateMachine STATTE_MACHINE;
static const StateTransForm STATE_MACHINE_TARNS_FROM[STATE_MACHINE_TRANS_CNT] = {
		{start, dev_online, establish, test_dev_online, NULL},
		{establish, motor_charge, halt, test_motor_charge, NULL},
		{halt, speed_up, operate, test_speed_up, NULL},
		{operate, emergency, halt, test_emergency, NULL},
		{operate, dev_fault, fault, test_dev_fault, NULL},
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

void state_machine_init(StateMachine* sm,  const StateTransForm from[], uint8_t from_cnt)
{
	assert(sm != NULL);
	assert(from != NULL);

	sm->form = from;
	sm->trans_cnt = STATE_MACHINE_TRANS_CNT;
	sm->state = start;
}
void state_machine_update(StateMachine* sm,  const EventID evt)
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
