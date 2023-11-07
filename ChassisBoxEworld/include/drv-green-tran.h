/*
 * drv-green-tran.h
 *
 *  Created on: 2023��10��18��
 *      Author: wangyanyu
 */

#ifndef INCLUDE_DRV_GREEN_TRAN_H_
#define INCLUDE_DRV_GREEN_TRAN_H_

#include "stdint.h"

#define GREEN_TRAN_INSTANCE_CNT (4UL)

#define GREEN_TRAN_STAT_ONLINE_ENABLE (1)
#define GREEN_TRAN_STAT_ONLINE_DISABLE (0)

//#define GREEN_TRAN_CAN_INS 			can1_ins
#define GREEN_TRAN_CAN_SUBSCRIBE 		can1_frame_subscribe
#define GREEN_TRAN_CAN_SEND_MAILBOX	TX_MAILBOX_CAN1

#define GREEN_TRAN_CAN_ID_CTRL (0x18ff32f0) // control frame
#define GREEN_TRAN_CAN_ID_STAT1 (0x18ff42f0) // state 1 motor motion
#define GREEN_TRAN_CAN_ID_STAT2 (0x18ff52f0) // state 2 motor device infomation
#define GREEN_TRAN_CAN_ID_ERR (0x18ff82f0) // fault information
#define GREEN_TRAN_CAN_ID_VER (0x18fdd2f0) // version info

#define GREEN_TRAN_CAN_FRAME_LEN (8UL)
#define GREEN_TRAN_CAN_TIMEOUT_MS (10)

// can frame value
#define GREEN_TRAN_CAN_ARG_ENABLE_DISABLE (0)
#define GREEN_TRAN_CAN_ARG_ENABLE_ENABLE (1)

#define GREEN_TRAN_CAN_ARG_DISCHARGE_DISABLE (0)
#define GREEN_TRAN_CAN_ARG_DISCHARGE_ENABLE (1)

#define GREEN_TRAN_CAN_ARG_CTRL_MODE_NO (0)
#define GREEN_TRAN_CAN_ARG_CTRL_MODE_SPEED (1) // speed mode 
#define GREEN_TRAN_CAN_ARG_CTRL_MODE_TORQUE (2) // torque mode 

#define GREEN_TRAN_CAN_ARG_GEAR_N (0)
#define GREEN_TRAN_CAN_ARG_GEAR_D (1)
#define GREEN_TRAN_CAN_ARG_GEAR_R (2)

#define GREEN_TRAN_CAN_ARG_HAND_BRAKE_DISABLE (0)
#define GREEN_TRAN_CAN_ARG_HAND_BRAKE_ENABLE (1)

#define GREEN_TRAN_CAN_ARG_BRAKE_PEDAL_DISABLE (0)
#define GREEN_TRAN_CAN_ARG_BRAKE_PEDAL_ENABLE (1)

#define GREEN_TRAN_CAN_ARG_POWER_LIMIT_MIN (1) 
#define GREEN_TRAN_CAN_ARG_POWER_LIMIT_MAX (251) 

#define GREEN_TRAN_CAN_ARG_DEMAND_TORQUE_MIN (-3200)  
#define GREEN_TRAN_CAN_ARG_DEMAND_TORQUE_MAX (3200)

#define GREEN_TRAN_CAN_ARG_DEMAND_SPEED_MIN (-6000) 
#define GREEN_TRAN_CAN_ARG_DEMAND_SPEED_MAX (12000)

// motor motion information
#define GREEN_TRAN_CAN_ARG_MOTOR_SPEED_MIN (-6000)
#define GREEN_TRAN_CAN_ARG_MOTOR_SPEED_MAX (12000)

#define GREEN_TRAN_CAN_ARG_MOTOR_TORQUE_MIN (-3200)
#define GREEN_TRAN_CAN_ARG_MOTOR_TORQUE_MAX (3200)

#define GREEN_TRAN_CAN_ARG_IPU_CURRENT_MIN (-1000)
#define GREEN_TRAN_CAN_ARG_IPU_CURRENT_MAX (1000)

#define GREEN_TRAN_CAN_ARG_FAIL_GRADE_NORMAL (0)
#define GREEN_TRAN_CAN_ARG_FAIL_GRADE_WARNING (2)
#define GREEN_TRAN_CAN_ARG_FAIL_GRADE_ERROR (3)
#define GREEN_TRAN_CAN_ARG_FAIL_GRADE_EMERGENCY (4)

#define GREEN_TRAN_CAN_ARG_WORK_MODE_READY (0)
#define GREEN_TRAN_CAN_ARG_WORK_MODE_ENABLE (1)
#define GREEN_TRAN_CAN_ARG_WORK_MODE_POWERUP (2)
#define GREEN_TRAN_CAN_ARG_WORK_MODE_ERROR (3)
#define GREEN_TRAN_CAN_ARG_WORK_MODE_AVH (4) // anti-slip slope controle
#define GREEN_TRAN_CAN_ARG_WORK_MODE_LIMIT_TORQUE_IN_SPEED (5)
#define GREEN_TRAN_CAN_ARG_WORK_MODE_LIMIT_SPEED_IN_TORQUE (6)
#define GREEN_TRAN_CAN_ARG_WORK_MODE_FAST_POWERDOWN (7)
#define GREEN_TRAN_CAN_ARG_WORK_MODE_TORQUE (8)
#define GREEN_TRAN_CAN_ARG_WORK_MODE_SPEED (9)

// motor device information
#define GREEN_TRAN_CAN_ARG_MOTOR_TEMPERATURE_MIN (-40)
#define GREEN_TRAN_CAN_ARG_MOTOR_TEMPERATURE_MAX (150)

#define GREEN_TRAN_CAN_ARG_IPU_TEMPERATURE_MIN (-40)
#define GREEN_TRAN_CAN_ARG_IPU_TEMPERATURE_MAX (150)

#define GREEN_TRAN_CAN_ARG_IPU_VOLTAGE_MIN (0)
#define GREEN_TRAN_CAN_ARG_IPU_VOLTAGE_MAX (800)

#define GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_DRIVE_MODE_MIN (0)
#define GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_DRIVE_MODE_MAX (3200)

#define GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_GENERATE_MODE_MIN (0)
#define GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_GENERATE_MODE_MAX (3200)


// fault information
#define GREEN_TRAN_CAN_ARG_DTC_CODE_MIN (0)
#define GREEN_TRAN_CAN_ARG_DTC_CODE_MAX (0xFFFF)

#define GREEN_TRAN_CAN_ARG_DTC_CNT_MIN (0)
#define GREEN_TRAN_CAN_ARG_DTC_CNT_MAX (0xFF)

#define GREEN_TRAN_CAN_ARG_DTC_LEVEL_MIN (0)
#define GREEN_TRAN_CAN_ARG_DTC_LEVEL_MAX (0xF)

typedef enum {
	enable,
	discharge,
	ctrl_mode,
	gear,
	hand_brake,
	brake_pedal,
	power_limit,
	demand_torque,
	demand_speed, 
}green_tran_cmd_ctrl_t;

typedef enum {
	motor_speed,
	motor_torque,
	ipu_current,
	fail_grade,
	work_mode,
}green_tran_cmd_motion_t;

typedef enum {
	motor_temperature,
	ipu_temperature,
	ipu_voltage,
	torque_limit_drive_mode,
	torque_limit_generate_mode,
}green_tran_cmd_dev_t;

typedef union {
	uint8_t out[GREEN_TRAN_CAN_FRAME_LEN];
	struct {
		uint8_t enable:1;
		uint8_t unuse_1:6;
		uint8_t discharge:1;
		uint8_t control_mode:2;
		uint8_t unuse_2:6;
		uint8_t gear:4;
		uint8_t hand_brake:2;
		uint8_t brake_pedal:2;
		// down this use set function, up this use . to set value
		uint8_t power_limit;
		uint8_t demand_torque_low;
		uint8_t demand_torque_high;
		uint8_t demand_speed_low;
		uint8_t demand_speed_high;
	}inner;
} green_tran_ctrl_t;

typedef union {
	uint8_t out[GREEN_TRAN_CAN_FRAME_LEN];
	struct {
		uint8_t motor_speed_low;
		uint8_t motor_speed_high;
		uint8_t motor_torque_low;
		uint8_t motor_torque_high;
		uint8_t ipu_current_low;
		uint8_t ipu_current_high;
		// up this use get function
		uint8_t fail_grade:4;
		uint8_t work_mode:4;
	}inner;
} green_tran_motion_t;


typedef union {
	uint8_t out[GREEN_TRAN_CAN_FRAME_LEN];
	struct {
		uint8_t motor_temperature;
		uint8_t ipu_temperature;
		// down this use get function
		uint8_t ipu_voltage_low;
		uint8_t ipu_voltage_high;
		uint8_t torque_limit_drive_mode_low;
		uint8_t torque_limit_drive_mode_high:4;
		uint8_t torque_limit_generate_mode_low:4;
		uint8_t torque_limit_generate_mode_high;
	}inner;
}green_tran_dev_t;

typedef union {
	uint8_t out[GREEN_TRAN_CAN_FRAME_LEN];
	struct {
		uint8_t unused;
		uint8_t code_low; // ������
		uint8_t code_high;
		uint8_t cnt; // ���ϼ��� ��λ 100ms
		uint8_t level;
	}inner;
}green_tran_faile_t;

typedef struct {
	uint8_t online;
	uint8_t init_flag;
	uint32_t tick_cnt;
	uint32_t tick_overflow;
}green_tran_stat_t;

typedef struct {
	uint8_t addr;
	uint32_t timeout_ms;
}green_tran_cfg_t;

typedef struct {
	green_tran_ctrl_t ctrl_can;
	green_tran_motion_t motion_can;
	green_tran_dev_t dev_can;
	green_tran_faile_t fail_can;
	green_tran_cfg_t config;
	green_tran_stat_t state;
}green_tran_t;

Result_t green_tran_init(green_tran_t *instance);
void green_tran_modify_hand_brake(uint8_t enable);
void green_tran_modify_speed(int16_t speed_set[]);
void green_tran_update();

#endif /* INCLUDE_DRV_GREEN_TRAN_H_ */
