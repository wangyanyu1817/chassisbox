#ifndef ERRCODE_H
#define ERRCODE_H

#include <stdint.h>

#define SUCCESS 0U
#define POINTER_NULL (11U)
#define CAN_EVENTS_CREAT_FAILED_CODE 1U
#define CAN_EVENTS_CREAT_FAILED_STR "create can recv event failed"

#define CAN_FIND_CALLBACK_FALIED_CODE 2U
#define CAN_FIND_CALLBACK_FALIED_STR "find can id callback failed"

#define CAN_FIND_CB_ID_ERR_CODE 3U
#define CAN_FIND_CB_ID_ERR_STR "find can id failed"

#define CAN_FIND_CB_BUFF_EMPTY_CODE 4U
#define CAN_FIND_CB_BUFF_EMPTY "can buff empty"

#define ENC_INIT_FAILED_CODE 5UL
#define ENC_INIT_FAILED_STR "enc init failed"

#define MOTOR_SET_TIMER_FAILED_CODE 6UL
#define MOTOR_SET_TIMER_FAILED "motor init timer failed"

#define MOTOR_START_TIMER_FAILE_CODE 6UL
#define MOTOR_START_TIMER_FAILED "motor start timer failed"

#define MOTOR_SET_SPEED_FAILED_CODE 7UL
#define MOTOR_SET_SPEED_FAILED "motor set speed failed"

#define ENC_START_TIMER_FAILE_CODE 8UL
#define ENC_START_TIMER_FAILE "enc start timer failed"

#define UART_INIT_FAILED_CODE (9UL)
#define UART_INIT_FAILED "uart init failed"

#define ADC_AD7190_INIT_FAILE_CODE (10UL)
#define ADC_AD7190_INIT_FAILE "adc ad7190 init failed"

#define UNKNOWN_FAILED_STR "unknown failed"

typedef unsigned short Result_t;

uint8_t get_timer_unique_id();
#endif
