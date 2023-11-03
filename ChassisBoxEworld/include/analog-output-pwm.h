
#ifndef ANALOG_OUTPUT_PWM_H
#define ANALOG_OUTPUT_PWM_H

typedef enum {
	PWM0,
	PWM1,
	PWM2,
	PWM3,
}PWM_ch;
#define CHECK_PWM_CH(ch) ((ch) == PWM0 || (ch) == PWM1 || (ch) == PWM2 || (ch) == PWM3)

#define ANANLOG_TEST_TIMER_UPDATE_INTERVAL		( 500UL )

status_t analog_output_init();
status_t analog_output_deinit();
void analog_output_stop_all();
status_t analog_output_update(PWM_ch ch, uint32_t duty);

//void analog_output_test_timer_callback(TimerHandle_t xTimer);
void analog_output_test_timer_callback();
#endif
