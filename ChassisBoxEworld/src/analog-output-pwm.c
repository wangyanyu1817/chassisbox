/*
 * 底盘驱动器模拟量输出模块，外设pwm
 * 通过四路pwm 驱动四路模拟量输出，每通道最大电流2.5A
 * */


#include "sdk_project_config.h"
//#include "status.h"

#include <analog-output-pwm.h>

int analog_init_flag = 0;

status_t analog_output_init()
{
	status_t status;
	if(analog_init_flag != 0){
		analog_output_deinit();
	}
	status = PWM_Init(&pwm_pal_1_instance, &pwm_pal_1_configs);
	if(status == STATUS_SUCCESS){
		analog_init_flag = 1;
	}
	analog_output_stop_all();
	return status;
}

status_t analog_output_deinit()
{

	return PWM_Deinit(&pwm_pal_1_instance);
}

void analog_output_stop_all()
{
	DEV_ASSERT(analog_init_flag != 0);
	for(int i = 0; i < pwm_pal_1_configs.numberOfPwmChannels; i++) {
		PWM_UpdateDuty(&pwm_pal_1_instance, pwm_pal_1_channels[i].channel, 0);
	}
}
/*
 * ch PWM_ch0 ~ PWM_ch3
 * duty 0 ~ 10000
 * */
status_t analog_output_update(PWM_ch ch, uint32_t duty)
{
	uint32_t du = 0;
	DEV_ASSERT(CHECK_PWM_CH(ch));
	DEV_ASSERT(analog_init_flag != 0);
	DEV_ASSERT(duty <= 10000 && duty >= 0);

//	du = round(pwm_pal_1_channels[ch].period / 100 * duty);
	du = duty;
	DEV_ASSERT(du <= pwm_pal_1_channels[ch].period);

	return PWM_UpdateDuty(&pwm_pal_1_instance, pwm_pal_1_channels[ch].channel, du);
}

void analog_output_test_timer_callback(void)
{
	static uint8_t max_duty = 10000;
	static uint8_t duty = 0;

	duty = (duty < max_duty) ? duty + 100 : 0;

	analog_output_update(PWM0, duty);
	analog_output_update(PWM1, duty);
	analog_output_update(PWM2, duty);
	analog_output_update(PWM3, duty);

}
