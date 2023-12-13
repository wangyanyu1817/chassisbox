/*
 * state_machine.c
 *
 *  Created on: 2023Äê11ÔÂ7ÈÕ
 *      Author: wangyanyu
 */
#include <assert.h>
#include <log.h>
#include <stdint.h>
#include "sdk_project_config.h"
#include "can-remoter.h"
#include "uart-remoter.h"
#include "util.h"
#include <state-machine.h>
#include "drv-keya-1t1.h"
#include "enc-oid.h"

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
		{start, self_check_ok, charge, self_check_ok_handle, NULL},
		{charge, motor_percharged, dispercharge, default_handle, NULL},
		{dispercharge, motor_charged, establish, default_handle, NULL},
		{establish, dev_online, halt, state_machine_dev_online_check, NULL},
		{halt, dev_offline, establish, default_handle, NULL},

		{halt, speed_up, operate, default_handle, NULL},
		{operate, dev_offline, establish, default_handle, NULL},
		{operate, dev_fault, fault, default_handle, NULL},
		{operate, remoter_offline, halt, default_handle, NULL},
		{operate, estop_enable, emergency, default_handle, NULL},

		{fault, dev_offline, establish, default_handle, NULL},
		{fault, reset, charge, reset_handle, NULL},
		{emergency, dev_offline, establish, default_handle, NULL},
		{emergency, estop_disable, halt, default_handle, NULL},
		{emergency, remoter_offline, halt, default_handle, NULL},
};
static void default_handle()
{
//	can_remoter_send_state();
	log_printf("State machine switch to %d\n", state_machine_get_state());
}

static void self_check_ok_handle()
{
	keya_start(); //motor start  precharge
//	state_machine_update(self_check_ok);
	default_handle();
}


static void reset_handle()
{
	keya_reset();
	default_handle();
}

void state_machine_dev_online_check()
{
	static last_remoter_online;
	if(establish > state_machine_get_state()) {
		return;
	}
	if(enc_oid_is_online() == false) {
		state_machine_update(dev_offline);
		return;
	}
	if(keya_is_online() == false) {
		state_machine_update(dev_offline);
		return;
	}
	if(uart_remoter_is_online() == false && last_remoter_online == true) {
		log_printf("uart remotor offline\r\n");
	}
	if(uart_remoter_is_online() == true && last_remoter_online == false) {
		log_printf("uart remotor online\r\n");
	}
	last_remoter_online = uart_remoter_is_online();
	if(establish == state_machine_get_state()) {
		state_machine_update(dev_online);
		default_handle();
	}
}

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
//	state_machine_update(self_check_ok);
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
