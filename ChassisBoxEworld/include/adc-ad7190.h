/*
 * adc-ad7190.h
 *
 *  Created on: 2023年10月16日
 *      Author: wangyanyu
 */

#ifndef ADC_AD7190_H_
#define ADC_AD7190_H_

#include "ad7190_generic/AD7190.h"


#define ADC_AD7190_CH_CNT (9U)

#define ADC_AD7190_CH_SWIECH_CNT (3U)
#define ADC_AD7190_CH2_CNT ( 1 << 3U ) // 通过模拟量开关 通道2接收8个通道的模拟量

#define ADC_AD7190_CH_SELECT_PORT0 (PTA)
#define ADC_AD7190_CH_SELECT_PIN0 (16)

#define ADC_AD7190_CH_SELECT_PORT1 (PTA)
#define ADC_AD7190_CH_SELECT_PIN1 (15)

#define ADC_AD7190_CH_SELECT_PORT2 (PTE)
#define ADC_AD7190_CH_SELECT_PIN2 (6)

//#define AD7190_TEST

#ifdef AD7190_TEST

#define ADC_AD7190_TEST_TIMER_INTERVAL ( 500UL / portTICK_PERIOD_MS )

extern TimerHandle_t adc_ad7190_timer;



void adc_ad7190_test_timer_callback(TimerHandle_t timer);

#endif

#define ADC_AD7190_CHIP_UPDATE (500) //MS
#define ADC_AD7190_SWITCH_TIMER_INTERVAL (500U)

int adc_ad7190_init();
void test_adc_ad7190_spi_read();
void test_adc_ad7190_lpspi();
void adc_ad7190_swtich_timer();

#endif /* ADC_AD7190_H_ */
