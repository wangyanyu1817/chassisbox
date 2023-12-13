/*
 * Copyright 2020 NXP
 * All rights reserved.
 *
 * NXP Confidential. This software is owned or controlled by NXP and may only be
 * used strictly in accordance with the applicable license terms. By expressly
 * accepting such terms or by downloading, installing, activating and/or otherwise
 * using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms. If you do not agree to be
 * bound by the applicable license terms, then you may not retain, install,
 * activate or otherwise use the software. The production use license in
 * Section 2.3 is expressly granted for this software.
 */


#include "sdk_project_config.h"

//#define RTOS


#ifdef RTOS
#include "FreeRTOS.h"

void app_init(void);
void app_start(void);
int main(void)
{
	app_init();
	app_start();
	for( ;; );
}

#else

#include <math.h>
#include "version.h"
#include "util.h"
#include <log.h>
#include "can0.h"
#include "can1.h"
#include "can2.h"
#include "adc-ad7190.h"
#include "analog-output-pwm.h"
#include "quad-inc-encoder.h"
#include "drv-keya-1t1.h"
#include <enc-oid.h>
#include "state-machine.h"
#include "angle-speed-ctrl.h"
#include "soft-spi.h"

//#include "can-remoter.h"
#include "uart-remoter.h"
#include "drv-green-tran.h"

#include "pin-ctrl.h"

typedef struct {
	bool over_flow;
	uint32_t interval; // ms
	uint32_t tick_cnt;
	void (*dev_update)(void);
	bool is_last;
}time_task_t;

void led_toggle(void);
void enc_oid_update();

#define TASK_CNT (20)
time_task_t tasks[TASK_CNT] = {
//		{
//				.dev_update = green_tran_update,
//				.interval = 10,
//				.tick_cnt = 0
//		},
//		{
//				.dev_update = can_remoter_update,
//				.interval = 200,
//				.tick_cnt = 0
//		},
//		{
//				.dev_update = analog_output_test_timer_callback,
//				.interval = ANANLOG_TEST_TIMER_UPDATE_INTERVAL,
//				.tick_cnt = 0
//		},
//		{
//				.dev_update = adc_ad7190_swtich_timer,
//				.interval = ADC_AD7190_SWITCH_TIMER_INTERVAL,
//				.tick_cnt = 0
//		},
//		{
//				.dev_update = test_adc_ad7190_spi_read,
//				.interval = ADC_AD7190_CHIP_UPDATE,
//				.tick_cnt = 0
//		},
//		{
//				.dev_update = test_soft_spi,
//				.interval = SOFT_SPI_TEST_INTERVAL,
//				.tick_cnt = 0
//		},
//		{
//				.dev_update = test_pin_out_timer_callback,
//				.interval = PIN_OUT_TIMER_INTERVAL,
//				.tick_cnt = 0
//		},

		{
				.dev_update = state_machine_dev_online_check,
				.interval = STATE_MACHINE_DEVICE_MONITOR_INTERVAL,
				.tick_cnt = 0
		},

		{
				.dev_update = keya_update,
				.interval = MOTOR_DEV_UPDATE_INTERVAL,
				.tick_cnt = 0
		},
//		{
//				.dev_update = keya_motor_addr_check,
//				.interval = MOTOR_DEV_ADDR_CHECK_INTERVAL,
//				.tick_cnt = 0
//		},
//		{
//				.dev_update = keya_motor_speed_print,
//				.interval = MOTOR_DEV_SPEED_PRINT_INTERVAL,
//				.tick_cnt = 0
//		},

		{
				.dev_update = enc_oid_update,
				.interval = ENC_OID_DEV_TIMEOUT,
				.tick_cnt = 0
		},
//		{
//				.dev_update = enc_oid_print,
//				.interval = ENC_OID_PRINT_MS,
//				.tick_cnt = 0
//		},
		{
				.dev_update = uart_remoter_update,
				.interval = REMOTER_CAN_TX_INTER,
				.tick_cnt = 0
		},
		{
				.dev_update = uart_remoter_rx_handle,
				.interval = REMOTER_CAN_RX_INTER,
				.tick_cnt = 0,
		},
		{
				.dev_update = angle_speed_ctrl_update,
				.interval = ANGLE_SPEED_CTRL_UPDATE_MS,
				.tick_cnt = 0,
		},
//		{
//				.dev_update = angle_speed_ctrl_print,
//				.interval = ANGLE_SPEED_CTRL_PRINT_MS,
//				.tick_cnt = 0,
//		},

//		{
//				.dev_update = angle_speed_ctrl_print,
//				.interval = ANGLE_SPEED_CTRL_PRINT_MS,
//				.tick_cnt = 0
//		},
		{
				.dev_update = led_toggle,
				.interval = 500,
				.tick_cnt = 0,
				.is_last = true,
		},
};

void timer_init(void)
{
	volatile uint32_t tick_now = OSIF_GetMilliseconds();
	OSIF_TimeDelay(0);
	for(int i = 0; i < TASK_CNT; i++) {
		tasks[i].tick_cnt = tasks[i].tick_cnt + tick_now + i; // same period tasks offset  phase
	}
}

void timer_run(void)
{
	volatile uint32_t tick_now = OSIF_GetMilliseconds();
	for(int i = 0; i < TASK_CNT; i++) {
		if(tasks[i].over_flow == false ) {
			if (tasks[i].tick_cnt <= tick_now) {
				tasks[i].dev_update();
				tasks[i].tick_cnt = tick_now + tasks[i].interval;
				if(tasks[i].tick_cnt < tick_now){
					tasks[i].over_flow = true;
				}
			}
		} else if (tasks[i].over_flow == true) {
			if (tasks[i].tick_cnt + tasks[i].interval <= tick_now + tasks[i].interval ) {
				tasks[i].dev_update();
				tasks[i].tick_cnt = tick_now + tasks[i].interval;
			}
			if (tick_now > tick_now + 1) {
				tasks[i].over_flow = false;
			}
		}
		if(tasks[i].is_last == true)
		{
			break;
		}
	}
}

void led_toggle(void)
{
//	log_printf("led toggle\n");
	PINS_DRV_TogglePins(PTD, 1 << 10);
//	PINS_DRV_TogglePins(PTB, 1 << 8);
//	PINS_DRV_TogglePins(PTA, 1 << 0);
//	PINS_DRV_TogglePins(PTA, 1 << 14);
//	PINS_DRV_TogglePins(PTA, 1 << 13);
//	PINS_DRV_TogglePins(PTA, 1 << 12);
//	PINS_DRV_TogglePins(PTA, 1 << 11);
}

int main(void)
{
	status_t status;

	status = CLOCK_SYS_Init(g_clockManConfigsArr, CLOCK_MANAGER_CONFIG_CNT,
                   g_clockManCallbacksArr, CLOCK_MANAGER_CALLBACK_CNT);
	DEV_ASSERT(status == STATUS_SUCCESS);

	status = CLOCK_SYS_UpdateConfiguration(0U, CLOCK_MANAGER_POLICY_AGREEMENT);
    DEV_ASSERT(status == STATUS_SUCCESS);

    status = PINS_DRV_Init(NUM_OF_CONFIGURED_PINS0, g_pin_mux_InitConfigArr0);
	DEV_ASSERT(status == STATUS_SUCCESS);

//	status = u1_init();
//	DEV_ASSERT(status == STATUS_SUCCESS);

//	uart_remoter_init();

	state_machine_init();

	can2_init();
	can1_init();
	can0_init();

	print_version();

	state_machine_update(self_check_ok);

//	ring_queue_test();


//	analog_output_init();
//
//	timer_init();
//
//	adc_ad7190_init();
//
//	quad_encoder_init();


	while(1) {
		timer_run();
	}
}


#endif
