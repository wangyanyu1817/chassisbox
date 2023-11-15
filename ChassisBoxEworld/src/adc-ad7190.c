/*
 * ADC_AD7190_ad7190.c
 *	单个7190和两个模拟量切换芯片ADG1408，实现9路模拟量输入模块
 *
 *  Created on: 2023年10月16日
 *      Author: wangyanyu
 */

#include "sdk_project_config.h"
#include "ad7190_generic/AD7190.h"
#include "ad7190_generic/TIME.h"
#include "assert.h"
#include "errcode.h"
#include "adc-ad7190.h"
#include "log.h"

//typedef struct {
//	GPIO_Type *port;
//	pins_channel_type_t pin;
//}adc_ad7190_switch_ch_t;
//
//adc_ad7190_switch_ch_t analog_ch[ADC_AD7190_CH_SWIECH_CNT] = {
//		{.port = ADC_AD7190_CH_SELECT_PORT0, .pin = ADC_AD7190_CH_SELECT_PIN0},
//		{.port = ADC_AD7190_CH_SELECT_PORT1, .pin = ADC_AD7190_CH_SELECT_PIN2},
//		{.port = ADC_AD7190_CH_SELECT_PORT2, .pin = ADC_AD7190_CH_SELECT_PIN2},
//};

//unsigned long adc_ad7190_conversion[];

void adc_ad7190_swich_analog_ch(uint8_t ch)
{
#if 0
	typedef void (Pin_Update)(GPIO_Type * const base,pins_channel_type_t pins);
	Pin_Update *pin_update;
	assert(ch < ADC_AD7190_CH_CNT);
	for(uint32_t i = 0; i < ADC_AD7190_CH_SWIECH_CNT; i++) {
		if((ch >> i) & 0x01) {
			pin_update = PINS_DRV_SetPins;
		} else {
			pin_update = PINS_DRV_ClearPins;
		}
		pin_update(analog_ch[i].port, (1 << analog_ch[i].pin));
	}
#else
	if((ch >> 0) & 0x01) {
		PINS_DRV_SetPins(ADC_AD7190_CH_SELECT_PORT0, (1 << ADC_AD7190_CH_SELECT_PIN0));
	} else {
		PINS_DRV_ClearPins(ADC_AD7190_CH_SELECT_PORT0, (1 << ADC_AD7190_CH_SELECT_PIN0));
	}

	if((ch >> 1) & 0x01) {
		PINS_DRV_SetPins(ADC_AD7190_CH_SELECT_PORT1, (1 << ADC_AD7190_CH_SELECT_PIN1));
	} else {
		PINS_DRV_ClearPins(ADC_AD7190_CH_SELECT_PORT1, (1 << ADC_AD7190_CH_SELECT_PIN1));
	}
	if((ch >> 2) & 0x01) {
		PINS_DRV_SetPins(ADC_AD7190_CH_SELECT_PORT2, (1 << ADC_AD7190_CH_SELECT_PIN2));
	} else {
		PINS_DRV_ClearPins(ADC_AD7190_CH_SELECT_PORT2, (1 << ADC_AD7190_CH_SELECT_PIN2));
	}
#endif
}

void adc_ad7190_swtich_timer()
{
	static uint8_t ch = 0;
	ch = (ch == 0) ? (0b111) : (0);
	log_printf("ad7190 switch ch %d\r\n", ch);
	adc_ad7190_swich_analog_ch(ch);
}
void test_adc_ad7190_lpspi()
{
	uint8_t data[5] = {0x60};
	uint8_t recv_data[5] = {};
	uint32_t bytesNumber = 2;
	LPSPI_DRV_MasterTransferBlocking(INST_LPSPI_1, data, recv_data, bytesNumber, OSIF_WAIT_FOREVER);
//	LPSPI_DRV_MasterTransferBlocking(INST_LPSPI_1, NULL, recv_data, bytesNumber, 0);
}
void test_adc_ad7190_spi_read()
{
    unsigned char status = 1;
    unsigned char regVal = 0;
    /* Allow at least 500 us before accessing any of the on-chip registers. */
    TIME_DelayMs(1);
    regVal = AD7190_GetRegisterValue(AD7190_REG_ID, 1, 1);
    log_printf("ad7190 read id : 0x%x\r\n", regVal);
}
int adc_ad7190_init()
{
//	Result_t status;
	uint64_t t;
	int temp;
	TIME_Init();
	temp = AD7190_Init();
	if(temp == 0) {
		return ADC_AD7190_INIT_FAILE_CODE;
	}
	t = AD7190_TemperatureRead();

	adc_ad7190_swich_analog_ch(0); // channle 0
	return SUCCESS;

}

int adc_ad7190_single_conversion(uint8_t ch, unsigned long *conv)
{
	assert(ch < ADC_AD7190_CH_CNT);
	assert(conv != NULL);
	if(ch == ADC_AD7190_CH_CNT - 1) { // 最后一个通道是从ad7190的差分通道1获取，其他通过ad7190的差分通道2获取
		AD7190_ChannelSelect(AD7190_CH_AIN1P_AIN2M);
		*conv = AD7190_SingleConversion();
		return SUCCESS;
	}
	adc_ad7190_swich_analog_ch(ch);
	TIME_DelayUs(5); //us
	AD7190_ChannelSelect(AD7190_CH_AIN3P_AIN4M);
	*conv = AD7190_SingleConversion();
	return SUCCESS;
}

#ifdef AD7190_TEST

void adc_ad7190_test_timer_callback(TimerHandle_t timer)
{
	Result_t result;
	unsigned long convs[ADC_AD7190_CH_CNT];
	if(adc_ad7190_init_flag == pdFALSE) {

		result = adc_ad7190_init();
		if(result == SUCCESS) {
			adc_ad7190_init_flag = pdTRUE;
		} else {
//			return;
		}
	}
	for(int i = 0; i < ADC_AD7190_CH_CNT; i++) {
		result = adc_ad7190_single_conversion(i,convs + i);
		if(result != SUCCESS) {
			u1_printf("ad7190 conversion failed ch: %d", i);
		}
	}
}
#endif
