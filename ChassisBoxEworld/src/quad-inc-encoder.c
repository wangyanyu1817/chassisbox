/*
 * quad-inc-encoder.c
 *
 *  Created on: 2023Äê10ÔÂ27ÈÕ
 *      Author: wangyanyu
 */

#include "sdk_project_config.h"
#include "quad-inc-encoder.h"

#define PI (3.4145926)
#define QUATD_ENCODER_RAD_PER_PLUSE (2 * PI / QUAD_ENCODER_PLUSE_NUM_CIRCLE)

static uint32_t QUAD_ENCODER_PULSE_CNT[QUAD_ENCODER_CNT];
static bool QUAD_ENCODER_DIR_NATIVE[QUAD_ENCODER_CNT]; // dir native enable flag
static float QUAAD_ENCODER_ANGULAR_VELOCITY[QUAD_ENCODER_CNT];
static bool QUAD_ENCODER_IRQ_ENABLE[QUAD_ENCODER_CNT];



void quad_encoder_0_1_gpio_callback()
{
	INT_SYS_DisableIRQGlobal();
    uint32_t ch_0_irq = PINS_DRV_GetPortIntFlag(QUAD_ENCODER_0_PHASE_A_PORT) &
                                           (1 << QUAD_ENCODER_0_PHASE_A_PIN);
    uint32_t ch_1_irq = PINS_DRV_GetPortIntFlag(QUAD_ENCODER_1_PHASE_A_PORT) &
                                           (1 << QUAD_ENCODER_1_PHASE_A_PIN);
    if(ch_0_irq != 0) {
    	PINS_DRV_ClearPinIntFlagCmd(QUAD_ENCODER_0_PHASE_A_PORT, QUAD_ENCODER_0_PHASE_A_PIN);
    	QUAD_ENCODER_PULSE_CNT[0]++;
    	QUAD_ENCODER_DIR_NATIVE[0] = ((PINS_DRV_ReadPins(QUAD_ENCODER_0_PHASE_A_GPIO) & (1 << QUAD_ENCODER_0_PHASE_A_PIN)) != 0) ? false : true;
    	QUAD_ENCODER_IRQ_ENABLE[0] = true;
    }
    if(ch_1_irq != 0) {
		PINS_DRV_ClearPinIntFlagCmd(QUAD_ENCODER_1_PHASE_A_PORT, QUAD_ENCODER_1_PHASE_A_PIN);
		QUAD_ENCODER_PULSE_CNT[1]++;
		QUAD_ENCODER_DIR_NATIVE[1] = ((PINS_DRV_ReadPins(QUAD_ENCODER_1_PHASE_A_GPIO) & (1 << QUAD_ENCODER_1_PHASE_A_PIN)) != 0) ? false : true;
		QUAD_ENCODER_IRQ_ENABLE[1] = true;
	}
    INT_SYS_EnableIRQGlobal();
}

void quad_encoder_2_gpio_callback()
{
	INT_SYS_DisableIRQGlobal();
    uint32_t ch_irq = PINS_DRV_GetPortIntFlag(QUAD_ENCODER_2_PHASE_A_PORT) &
                                           (1 << QUAD_ENCODER_2_PHASE_A_PIN);
    if(ch_irq != 0) {
    	PINS_DRV_ClearPinIntFlagCmd(QUAD_ENCODER_2_PHASE_A_PORT, QUAD_ENCODER_2_PHASE_A_PIN);
    	QUAD_ENCODER_PULSE_CNT[2]++;
    	QUAD_ENCODER_DIR_NATIVE[2] = ((PINS_DRV_ReadPins(QUAD_ENCODER_2_PHASE_A_GPIO) & (1 << QUAD_ENCODER_2_PHASE_A_PIN)) != 0) ? false : true;
    	QUAD_ENCODER_IRQ_ENABLE[2] = true;
    }
    INT_SYS_EnableIRQGlobal();
}
void quad_encoder_3_gpio_callback()
{
	INT_SYS_DisableIRQGlobal();
	uint32_t ch_irq = PINS_DRV_GetPortIntFlag(QUAD_ENCODER_3_PHASE_A_PORT) &
	                                           (1 << QUAD_ENCODER_3_PHASE_A_PIN);
	if(ch_irq != 0) {
		PINS_DRV_ClearPinIntFlagCmd(QUAD_ENCODER_3_PHASE_A_PORT, QUAD_ENCODER_3_PHASE_A_PIN);
		QUAD_ENCODER_PULSE_CNT[3]++;
		QUAD_ENCODER_DIR_NATIVE[3] = ((PINS_DRV_ReadPins(QUAD_ENCODER_3_PHASE_A_GPIO) & (1 << QUAD_ENCODER_3_PHASE_A_PIN)) != 0) ? false : true;
		QUAD_ENCODER_IRQ_ENABLE[3] = true;

	}
	INT_SYS_EnableIRQGlobal();
}
void quad_encoder_timer_callback(void * userData)
{
	INT_SYS_DisableIRQGlobal();
	for(int i = 0; i < QUAD_ENCODER_CNT; i++) {
		if (QUAD_ENCODER_IRQ_ENABLE[i] != true) {
			continue;
		}
//		QUAAD_ENCODER_ANGULAR_VELOCITY[i] = QUAD_ENCODER_PULSE_CNT[i] * QUATD_ENCODER_RAD_PER_PLUSE / (QUAD_ENCODER_TIMER_IRQ_INTERVAL / 1000.f);
		QUAAD_ENCODER_ANGULAR_VELOCITY[i] = QUAD_ENCODER_PULSE_CNT[i] * 2 * PI / QUAD_ENCODER_TIMER_IRQ_INTERVAL;
		QUAAD_ENCODER_ANGULAR_VELOCITY[i] = (QUAD_ENCODER_DIR_NATIVE[i] == true) ? (-QUAAD_ENCODER_ANGULAR_VELOCITY[i]) : (QUAAD_ENCODER_ANGULAR_VELOCITY[i]);
		QUAD_ENCODER_PULSE_CNT[i] = 0;
	}
	INT_SYS_EnableIRQGlobal();
}
void quad_encoder_gpio_init()
{

    /* Setup pins interrupt */
//    PINS_DRV_SetPinIntSel(QUAD_ENCODER_0_PHASE_A_PORT, QUAD_ENCODER_0_PHASE_A_PIN, PORT_INT_RISING_EDGE);
    PINS_DRV_SetPinIntSel(QUAD_ENCODER_0_PHASE_B_PORT, QUAD_ENCODER_0_PHASE_B_PIN, PORT_INT_RISING_EDGE);

    PINS_DRV_SetPinIntSel(QUAD_ENCODER_1_PHASE_A_PORT, QUAD_ENCODER_1_PHASE_A_PIN, PORT_INT_RISING_EDGE);
//    PINS_DRV_SetPinIntSel(QUAD_ENCODER_1_PHASE_B_PORT, QUAD_ENCODER_1_PHASE_B_PIN, PORT_INT_RISING_EDGE);

    PINS_DRV_SetPinIntSel(QUAD_ENCODER_2_PHASE_A_PORT, QUAD_ENCODER_2_PHASE_A_PIN, PORT_INT_RISING_EDGE);
//    PINS_DRV_SetPinIntSel(QUAD_ENCODER_2_PHASE_B_PORT, QUAD_ENCODER_2_PHASE_B_PIN, PORT_INT_RISING_EDGE);

    PINS_DRV_SetPinIntSel(QUAD_ENCODER_3_PHASE_A_PORT, QUAD_ENCODER_3_PHASE_A_PIN, PORT_INT_RISING_EDGE);
//    PINS_DRV_SetPinIntSel(QUAD_ENCODER_3_PHASE_B_PORT, QUAD_ENCODER_3_PHASE_B_PIN, PORT_INT_RISING_EDGE);

    /* Install pins ISR */
    INT_SYS_InstallHandler(QUAD_ENCODER_0_1_IRQ, &quad_encoder_0_1_gpio_callback, NULL);
    INT_SYS_InstallHandler(QUAD_ENCODER_2_IRQ, &quad_encoder_2_gpio_callback, NULL);
    INT_SYS_InstallHandler(QUAD_ENCODER_3_IRQ, &quad_encoder_3_gpio_callback, NULL);

    /* Enable pins interrupt */
    INT_SYS_EnableIRQ(QUAD_ENCODER_0_1_IRQ);
    INT_SYS_EnableIRQ(QUAD_ENCODER_2_IRQ);
    INT_SYS_EnableIRQ(QUAD_ENCODER_3_IRQ);
    INT_SYS_EnableIRQGlobal();
}

void quad_encoder_timer_init()
{
	status_t status;
	uint64_t ftmResolution;

    /* Initialize TIMING over FTM2 */
    status = TIMING_Init(&QUAD_ENCODER_TIMER_INS, &QUAD_ENCODER_TIMER_CONFIG);
    DEV_ASSERT(status == STATUS_SUCCESS);

    /* Get tick resolution in nanosecond unit for TIMING over FTM2 */
    status = TIMING_GetResolution(&QUAD_ENCODER_TIMER_INS, TIMER_RESOLUTION_TYPE_MICROSECOND, &ftmResolution);
    DEV_ASSERT(status == STATUS_SUCCESS);

    TIMING_StartChannel(&QUAD_ENCODER_TIMER_INS, QUAD_ENCODER_TIMER_CHANNLE, PERIOD_BY_US/ftmResolution);
}

void quad_encoder_init()
{
	quad_encoder_gpio_init();
	quad_encoder_timer_init();
}
