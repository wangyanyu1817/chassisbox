/***************************************************************************//**
 *   @file   TIME.c
 *   @brief  Implementation of TIME Driver.
 *   @author Dan Nechita
********************************************************************************
 * Copyright 2012(c) Analog Devices, Inc.
 *
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *  - Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *  - Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 *  - Neither the name of Analog Devices, Inc. nor the names of its
 *    contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *  - The use of this software may or may not infringe the patent rights
 *    of one or more patent holders.  This license does not release you
 *    from the requirement that you obtain separate licenses from these
 *    patent holders to use this software.
 *  - Use of the software either in source or binary form, must be run
 *    on or directly connected to an Analog Devices Inc. component.
 *
 * THIS SOFTWARE IS PROVIDED BY ANALOG DEVICES "AS IS" AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, NON-INFRINGEMENT,
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL ANALOG DEVICES BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, INTELLECTUAL PROPERTY RIGHTS, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
*******************************************************************************/

/******************************************************************************/
/***************************** Include Files **********************************/
/******************************************************************************/
#include "TIME.h"
#include "sdk_project_config.h"
#include "osif.h"

/******************************************************************************/
/************************ Variables Declarations ******************************/
/******************************************************************************/

uint64_t tick_us;
volatile uint64_t count_us;
uint16_t delay_us;
volatile uint8_t timeout_flag;

static uint64_t ftmResolution;

/******************************************************************************/
/************************ Functions Definitions *******************************/
/******************************************************************************/

/*!
 * @brief: The callback function of timing over LPTMR channel 0.
 *         The callback function cnt 1 microseconds
 */
void AD7190_timer_callback(void * userData)
{
    (void)userData;
    if(timeout_flag == 0) {
		timeout_flag = 1;
        TIMING_StopChannel(&AD7190_TIMER_INS, AD7190_TIMER_CHANNEL);
    }
//    if(delay_us > 0){
//    	--delay_us;
//    }
//	if(delay_us == 0)
//		TIMING_StopChannel(&timingLptmrInst0, AD7190_TIMER_CHANNEL);
    count_us++;

    /* Toggle LED_BLUE */
//    PINS_DRV_TogglePins(LED_GPIO_PORT, (1 << LED_BLUE));
}
/***************************************************************************//**
 * @brief Initializes the timer used in this driver.
 *
 * @return status - Result of the initialization procedure.
 *                  Example: 1 - if initialization was successful;
 *                           0 - if initialization was unsuccessful.
*******************************************************************************/
unsigned char TIME_Init(void)
{
    // Add your code here.
	status_t status;

    /* Initialize TIMING over LPIT */
    status = TIMING_Init(&AD7190_TIMER_INS, &AD7190_TIMER_CONFIG);
    DEV_ASSERT(status == STATUS_SUCCESS);

    /* Get tick resolution in nanosecond unit for TIMING over LPIT */
    status = TIMING_GetResolution(&AD7190_TIMER_INS, TIMER_RESOLUTION_TYPE_NANOSECOND, &ftmResolution);
    DEV_ASSERT(status == STATUS_SUCCESS);
    return 1;

}

/***************************************************************************//**
 * @brief The timer begins to count in steps of microseconds(us) until the user
 *        calls a stop measurement function.
 *
 * @return None.
*******************************************************************************/
void TIME_StartMeasure(void)
{
    // Add your code here.
    /* Start FTM0 channel 0 counting with the period is 1 us,
       the period in tick = the period in microsecond / LPIT tick resolution in nanosecond */
    TIMING_StartChannel(&AD7190_TIMER_INS, AD7190_TIMER_CHANNEL, US_PERIOD_BY_NS/ftmResolution);
	count_us = 0;
}

/***************************************************************************//**
 * @brief Stops the measurement process when the functions is called.
 *
 * @return Time(in microseconds) elapsed since the measurement began.
*******************************************************************************/
unsigned long TIME_StopMeasure(void)
{
    // Add your code here.
	TIMING_StopChannel(&AD7190_TIMER_INS, AD7190_TIMER_CHANNEL);
	return count_us;
}

/***************************************************************************//**
 * @brief Creates a delay of microseconds.
 *
 * @return None.
*******************************************************************************/
void TIME_DelayUs(unsigned short usUnits)
{
    // Add your code here.
//	uint64_t start_us;
	delay_us = usUnits;
	timeout_flag = 0;
	TIMING_StartChannel(&AD7190_TIMER_INS, AD7190_TIMER_CHANNEL, delay_us * US_PERIOD_BY_NS/ftmResolution);
//	while(TIMING_GetRemaining(&timingLptmrInst0, AD7190_TIMER_CHANNEL) != 0);

	while(timeout_flag == 0);
	//	TIME_StopMeasure();
}

/***************************************************************************//**
 * @brief Creates a delay of milliseconds.
 *
 * @return None.
*******************************************************************************/
void TIME_DelayMs(unsigned short msUnits)
{
    // Add your code here.
//	delay_us = msUnits * 1000;
////	TIME_StartMeasure();
//	timeout_flag = 0;
//	TIMING_StartChannel(&AD7190_TIMER_INS, AD7190_TIMER_CHANNEL, delay_us * US_PERIOD_BY_NS/ftmResolution);
//
//	while(timeout_flag == 0);

	OSIF_TimeDelay(msUnits);
}
