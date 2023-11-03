/*
 * app.c
 *
 *  Created on: 2023年10月10日
 *      Author: wangyanyu
 */

#include "FreeRTOS.h"
#include "timers.h"
#include "sdk_project_config.h"

#include "errcode.h"
#include "version.h"
#include "uart.h"
#include "util.h"
//#include "canrecv.h"
#include "enc_oid.h"
#include "analog-output-pwm.h"
#include "drv-keya-1t1.h"

#define AD7190_TEST
#include "adc-ad7190.h"

/* The LED will remain on a full 500ms. */
#define LED_TIMER_PERIOD_MS		( 500UL / portTICK_PERIOD_MS )

static uint8_t DEVID = 0;
/* The LED software timer.  This uses prvButtonLEDTimerCallback() as its callback
function. */
static TimerHandle_t xLEDTimer = NULL;

static void LED_Task( void *pvParameters )
{
	(void) pvParameters;
	while(1)
	{
		PINS_DRV_TogglePins(PTD, 1 << 10);
		vTaskDelay(500);
		u1_printf("loop led");
	}
}
static void LED_Timer_CallBack( TimerHandle_t xTimer )
{
	(void) xTimer;

	PINS_DRV_TogglePins(PTD, 1 << 10);
//	xTimerReset(xTimer, 0);
//	u1_printf("loop led");

}
/*-----------------------------------------------------------*/

void app_init(void)
{
	status_t status;
	Result_t result;

    /* Initialize and configure clocks
     *  -   Setup system clocks, dividers
     *  -   see clock manager component for more details
     */
    CLOCK_SYS_Init(g_clockManConfigsArr, CLOCK_MANAGER_CONFIG_CNT,
                   g_clockManCallbacksArr, CLOCK_MANAGER_CALLBACK_CNT);
    CLOCK_SYS_UpdateConfiguration(0U, CLOCK_MANAGER_POLICY_AGREEMENT);

    /* Initialize pins
     *  -   See PinSettings component for more info
     */
	PINS_DRV_Init(NUM_OF_CONFIGURED_PINS0, g_pin_mux_InitConfigArr0);

//    status = u1_init();
//    DEV_ASSERT(status == STATUS_SUCCESS);

//    status = analog_output_init();
//    DEV_ASSERT(status == STATUS_SUCCESS);

//    result = adc_ad7190_init();
//    DEV_ASSERT(status == SUCCESS);

//	print_version();


//	CAN0_Init();
//	CAN1_Init();
//	CAN2_Init();

//	result = enc_oid_init();
//	if(result != SUCCESS)
//	{
//		u1_printf("init enc failed 0x%x\r\n",result);
//	}
//	enc_oid_start();
//	result = keya_init();
//	if(result != SUCCESS)
//	{
//		u1_printf("init motor failed 0x%x\r\n",result);
//	}

//	result = can_remoter_init();
//	if(result != SUCCEED)
//	{
//		u1_printf("init remoter failed 0x%x\r\n",result);
//	}


//	CAN0_recvin_msgbuff(); // 开始接收
//	CAN1_recvin_msgbuff();
//	CAN2_recvin_msgbuff();
}
/*-----------------------------------------------------------*/

void app_start(void)
{
	/* Create the software timer that is responsible for turning off the LED
	if the button is not pushed within 5000ms, as described at the top of
	this file. */
	xLEDTimer = xTimerCreate( "LEDTimer", 			/* A text name, purely to help debugging. */
								LED_TIMER_PERIOD_MS,	/* The timer period, in this case 5000ms (5s). */
								pdTRUE,						/* This is not one shot timer, so xAutoReload is set to pdTRUE. */
								( void * ) 0,					/* The ID is not used, so can be set to anything. */
								LED_Timer_CallBack		/* The callback function that switches the LED off. */
							);
	if(xLEDTimer != NULL) {
		if (xTimerStart( xLEDTimer, 0 ) != pdPASS){
			u1_printf("start led timer failed");
		}
	}

//	/* Create the software timer that is responsible for update keya motor device update. */
//	keyaTimer = xTimerCreate( "KEYATimer", 			/* A text name, purely to help debugging. */
//								MOTOR_TIMER_PERIOD_MS,	/* The timer period, in this case 5000ms (5s). */
//								pdTRUE,						/* This is not one shot timer, so xAutoReload is set to pdTRUE. */
//								( void * ) 0,					/* The ID is not used, so can be set to anything. */
//								keya_timer_callback		/* The callback function that switches the LED off. */
//							);
//	if(keyaTimer != NULL) {
//		if (xTimerStart( keyaTimer, 0) != pdPASS){
//			u1_printf("start keya timer failed");
//		}
//	}
//	// 定时器回调函数处理时间大于定时器间隔时间会导致其他定时器无法触发，can通信等待时间等阻塞操作需要注意

//	/* Create the software timer that is responsible for test analog update. */
//	analog_test_timer = xTimerCreate( "ANALOGTimer", 			/* A text name, purely to help debugging. */
//								ANANLOG_TEST_TIMER_UPDATE_INTERVAL,	/* The timer period, in this case 5000ms (5s). */
//								pdTRUE,						/* This is not one shot timer, so xAutoReload is set to pdTRUE. */
//								( void * ) 0,					/* The ID is not used, so can be set to anything. */
//								analog_output_test_timer_callback		/* The callback function that switches the LED off. */
//							);
//	if(analog_test_timer != NULL) {
//		if (xTimerStart( analog_test_timer, 0 ) != pdPASS){
//			u1_printf("start analog test timer failed");
//		}
//	}
//	/* Create the software timer that is responsible for test analog update. */
//	adc_ad7190_timer = xTimerCreate( "ad7190 Timer", 			/* A text name, purely to help debugging. */
//								ADC_AD7190_TEST_TIMER_INTERVAL,	/* The timer period, in this case 5000ms (5s). */
//								pdTRUE,						/* This is not one shot timer, so xAutoReload is set to pdTRUE. */
//								( void * ) 0,					/* The ID is not used, so can be set to anything. */
//								adc_ad7190_test_timer_callback		/* The callback function that test all ad in. */
//							);
//	if(adc_ad7190_timer != NULL) {
//		if (xTimerStart( adc_ad7190_timer, 0 ) != pdPASS){
//			u1_printf("start adc ad7190 test timer failed");
//		}
//	}
//	/* Define can0 can1 can2 recv task. */
//	xTaskCreate(	(TaskFunction_t	) 					CAN_queue_recv_task,
//					(        char * ) 					"can queue recv task",
//					(const configSTACK_DEPTH_TYPE)	    configMINIMAL_STACK_SIZE ,
//					(void *				 	) 			NULL,
//					(UBaseType_t	  ) 				8,
//					(TaskHandle_t *) 					NULL ) ;

	/* Start the tasks and timer running. */
	vTaskStartScheduler();
}
/*-----------------------------------------------------------*/

