/*
 * drv-green-run.h
 *
 *  Created on: 2023年10月18日
 *      Author: wangyanyu
 */

#ifndef INCLUDE_DRV_GREEN_RUN_H_
#define INCLUDE_DRV_GREEN_RUN_H_

#include "stdint.h"
#define GREEN_RUN_CAN_ID_STAT1 (0x0C61D1D0) // 运动状态
#define GREEN_RUN_CAN_ID_STAT2 (0x0C62D1D0) // 设备状态
#define GREEN_RUN_CAN_ID_CTRL (0x0C64D1D0) // 控制

#define GREEN_RUN_CAN_FRAME_LEN (8UL)

// 接收到的驱动电机的运动状态
#define GREEN_RUN_CAN_ARG_MOTOR_TORQUE_MIN (-5000) // 1NM/BIT
#define GREEN_RUN_CAN_ARG_MOTOR_TORQUE_MAX (5000)

#define GREEN_RUN_CAN_ARG_MOTOR_SPEED_MIN (0) // 0.125RPM/BIT
#define GREEN_RUN_CAN_ARG_MOTOR_SPEED_MAX (8031.875)

#define GREEN_RUN_CAN_ARG_STAT_CONTACTOR_CLOSE (0) // 接触器闭合
#define GREEN_RUN_CAN_ARG_STAT_CONTACTOR_OPEN (1)

#define GREEN_RUN_CAN_ARG_STAT_STOP (0) // 电机控制器停机
#define GREEN_RUN_CAN_ARG_STAT_RUN (1)

#define GREEN_RUN_CAN_ARG_STAT_IDLING (0) // 电机空转
#define GREEN_RUN_CAN_ARG_STAT_DRIVEN (1)
#define GREEN_RUN_CAN_ARG_STAT_BRAKING (2)

#define GREEN_RUN_CAN_ARG_STAT_DIR_FORWARD (1)
#define GREEN_RUN_CAN_ARG_STAT_DIR_BACKWARD (2)

#define GREEN_RUN_CAN_ARG_STAT_INIT (0)
#define GREEN_RUN_CAN_ARG_STAT_READY (1)
#define GREEN_RUN_CAN_ARG_STAT_NORMAL (2)
#define GREEN_RUN_CAN_ARG_STAT_FAULT (3)

#define GREEN_RUN_CAN_ARG_FAULT_LEVEL ()
#define GREEN_RUN_CAN_ARG_FAULT_DEVICE_ID ()
#define GREEN_RUN_CAN_ARG_FAULT_CODE ()

// 接收到的驱动电机的设备状态

#define GREEN_RUN_CAN_ARG_MOTOR_VOLTAGE_MIN (0) // 0.015V/BIT
#define GREEN_RUN_CAN_ARG_MOTOR_VOLTAGE_MAX (980)

#define GREEN_RUN_CAN_ARG_MOTOR_CURRENT_MIN (0) // 0.05A/BIT
#define GREEN_RUN_CAN_ARG_MOTOR_CURRENT_MAX (800)

#define GREEN_RUN_CAN_ARG_MOTOR_POWER_MIN (0) // 1KW/BIT
#define GREEN_RUN_CAN_ARG_MOTOR_POWER_MAX (250)

#define GREEN_RUN_CAN_ARG_MOTOR_TEMPERATURE_MIN (-40) // 1/BIT
#define GREEN_RUN_CAN_ARG_MOTOR_TEMPERATURE_MAX (210)

#define GREEN_RUN_CAN_ARG_IPU_TEMPERATURE_MIN (-40)
#define GREEN_RUN_CAN_ARG_IPU_TEMPERATURE_MAX (210 )

#define GREEN_RUN_CAN_ARG_CTRL_MODE_TURQUE (0) // 转矩控制
#define GREEN_RUN_CAN_ARG_CTRL_MODE_SPEED (1) // 转速控制

// 发送给驱动电机驱动器的控制信息
#define GREEN_RUN_CAN_ARG_SWITCH_STAT_STOP (1) // 电机切换到停机状态
#define GREEN_RUN_CAN_ARG_SWITCH_STAT_RUN (1) // 电机切换到运行状态

#define GREEN_RUN_CAN_ARG_SWITCH_MODE_IDLING (0) // 电机切换到空转模式
#define GREEN_RUN_CAN_ARG_SWITCH_MODE_DRIVE (1) // 电机切换到驱动模式
#define GREEN_RUN_CAN_ARG_SWITCH_MODE_BRAKING (2)// 电机切换到制动模式

#define GREEN_RUN_CAN_ARG_SWITCH_CTRL_TORQUE (0) // 电机切换到转矩控制
#define GREEN_RUN_CAN_ARG_SWITCH_CTRL_SPEED (1) // 电机切换到速度控制

#define GREEN_RUN_CAN_ARG_SWITCH_HAND_BRAING_ENABLE (0) // 手刹使能
#define GREEN_RUN_CAN_ARG_SWITCH_HAND_BRAING_DISABLE (1) // 手刹失能

#define GREEN_RUN_CAN_ARG_SWITCH_BRAING_DISABLE (0) // 刹车失能
#define GREEN_RUN_CAN_ARG_SWITCH_BRAING_ENABLE (1) // 刹车使能

#define GREEN_RUN_CAN_ARG_SWITCH_ACCELERATOR_DISABLE (0) // 油门失能
#define GREEN_RUN_CAN_ARG_SWITCH_ACCELERATOR_ENABLE (1) // 油门失能

#define GREEN_RUN_CAN_ARG_SWITCH_GEAR_NONE (0)
#define GREEN_RUN_CAN_ARG_SWITCH_GEAR_FORWARD (1)
#define GREEN_RUN_CAN_ARG_SWITCH_GEAR_BACKWARD (2)

#define GREEN_RUN_CAN_ARG_SWITCH_TORQUE_MIN (-5000) // 1NM/BIT
#define GREEN_RUN_CAN_ARG_SWITCH_TORQUE_MAX (5000)

#define GREEN_RUN_CAN_ARG_SWITCH_SPEED_MIN (0)
#define GREEN_RUN_CAN_ARG_SWITCH_SPEED_MAX (8031.875)

#define GREEN_RUN_CAN_ARG_SWITCH_RESET_DISABLE (0)
#define GREEN_RUN_CAN_ARG_SWITCH_RESET_ENABLE (1)

#define GREEN_RUN_CAN_ARG_SWITCH_RESET_DISABLE (0)
#define GREEN_RUN_CAN_ARG_SWITCH_RESET_ENABLE (1)

#define GREEN_RUN_CAN_ARG_SWITCH_FAST_POWERDOWN_DISABLE (0)
#define GREEN_RUN_CAN_ARG_SWITCH_FAST_POWERDOWN_ENABLE (1)

typedef union {
	uint8_t out[GREEN_RUN_CAN_FRAME_LEN];
	struct {
		uint8_t motor_torque_low;
		uint8_t motor_torque_high;
		uint8_t motor_speed_low;
		uint8_t motor_speed_high;
		uint8_t contactor:1; // 接触器
		uint8_t run:1; // run or stop
		uint8_t driver_mode:2;
		uint8_t dir:2;
		uint8_t state:2;
		uint8_t fault_level;
		uint8_t fault_dev_id;
		uint8_t fault_code;
	}inner;
}green_run_motion_t;

typedef union {
	uint8_t out[GREEN_RUN_CAN_FRAME_LEN];
	struct {
		uint8_t motor_voltage_low;
		uint8_t motor_voltage_high;
		uint8_t motor_current_low;
		uint8_t motor_current_high;
		uint8_t motor_power;
		uint8_t motor_temperature;
		uint8_t ipu_temperature;
		uint8_t ctrl_mode:2;
		uint8_t unused:6;
	}inner;
}green_run_dev_t;

typedef union {
	uint8_t out[GREEN_RUN_CAN_FRAME_LEN];
	struct {
		uint8_t work_state:2;
		uint8_t work_mode:2;
		uint8_t dir:2;
		uint8_t control_mode:2;
		uint8_t hand_brake:2;
		uint8_t brake:1;
		uint8_t acceleratur:1; // 油门
		uint8_t gear:2;
		uint8_t :0;
		uint8_t demand_torque_low;
		uint8_t demand_torque_high;
		uint8_t demand_speed_low;
		uint8_t demand_speed_middle;
		uint8_t demand_speed_high:7;

		uint8_t reset:1;
		uint8_t fase_power_down:1;
		uint8_t :0;
	}inner;
}green_run_ctrl_t;

#if 0
#define PRI_FIELD_DEL_LEN (10)
#define PRI_WIDHT_DEL (10)
#define STRU_FIELD_NAME_LEN (100)
#define STRU_MAX_NUM (20)
typedef struct 
{
	int field_len;
	char field_name[STRU_FIELD_NAME_LEN];
}FIELD_PRO;

typedef struct 
{
	int field_num;
	FIELD_PRO field_pro[STRU_MAX_NUM];
}STRUCT_PUB_CONF;

#define motor_torque_low_name "motor_torque_low"
#define motor_torque_high_name "motor_torque_high"
#define motor_speed_low_name "motor_speed_low"
#define motor_speed_high_name "motor_speed_high"
#define contactor_name "contactor"
#define run_name "run"
#define driver_mode_name "driver_mode"
#define dir_name "dir"
#define state_name "state"
#define fault_level_name "fault_level"
#define fault_dev_id_name "fault_dev_id"
#define fault_code_name "fault_code"

#define motor_torque_low_len (1)
#define motor_torque_high_len (1)
#define motor_speed_low_len (1)
#define motor_speed_high_len (1)
#define contactor_len (1)
#define run_len (1)
#define driver_mode_len (1)
#define dir_len (1)
#define state_len (1)
#define fault_level_len (1)
#define fault_dev_id_len (1)
#define fault_code_len (1)

const STRUCT_PUB_CONF motion_struct = {
	.field_num = 12,
	.field_pro = {
		{.field_len = motor_torque_low_len, .field_name = motor_torque_low_name},
		{.field_len = motor_torque_high_len, .field_name = motor_torque_high_name},
		{.field_len = motor_speed_low_len, .field_name = motor_speed_low_name},
		{.field_len = motor_speed_high_len, .field_name = motor_speed_high_name},
		{.field_len = contactor_len, .field_name = contactor_name},
		{.field_len = run_len, .field_name = run_name},
		{.field_len = driver_mode_len, .field_name = driver_mode_name},
		{.field_len = dir_len, .field_name = dir_name},
		{.field_len = state_len, .field_name = state_name},
		{.field_len = fault_level_len, .field_name = fault_level_name},
		{.field_len = fault_dev_id_len, .field_name = fault_dev_id_name},
		{.field_len = fault_code_len, .field_name = fault_code_name},
	}
};

#define motor_voltage_low_name "motor_voltage_low"
#define motor_voltage_high_name "motor_voltage_high"
#define motor_current_low_name "motor_current_low"
#define motor_current_high_name "motor_current_high"
#define motor_power_name "motor_power"
#define motor_temperature_name "motor_temperature"
#define ipu_temperature_name "ipu_temperature"
#define ctrl_mode_name "ctrl_mode"
#define unused_name "unused"

#define motor_voltage_low_len (1)
#define motor_voltage_high_len (1)
#define motor_current_low_len (1)
#define motor_current_high_len (1)
#define motor_power_len (1)
#define motor_temperature_len (1)
#define ipu_temperature_len (1)
#define ctrl_mode_len (1)
#define unused_len (1)

const STRUCT_PUB_CONF dev_struct = {
	.field_num = 9,
	.field_pro = {
		{.field_len = motor_voltage_low_len, .field_name = motor_voltage_low_name},
		{.field_len = motor_voltage_high_len, .field_name = motor_voltage_high_name},
		{.field_len = motor_current_low_len, .field_name = motor_current_low_name},
		{.field_len = motor_current_high_len, .field_name = motor_current_high_name},
		{.field_len = motor_power_len, .field_name = motor_power_name},
		{.field_len = motor_temperature_len, .field_name = motor_temperature_name},
		{.field_len = ipu_temperature_len, .field_name = ipu_temperature_name},
		{.field_len = ctrl_mode_len, .field_name = ctrl_mode_name},
		{.field_len = unused_len, .field_name = unused_name},
	}
};


#define work_state_len (1)
#define work_mode_len (1)
#define dir_len (1)
#define control_mode_len (1)
#define hand_brake_len (1)
#define brake_len (1)
#define acceleratur_len (1)
#define gear_len (1)
#define demand_torque_low_len (1)
#define demand_torque_high_len (1)
#define demand_speed_low_len (1)
#define demand_speed_middle_len (1)
#define demand_speed_high_len (1)
#define reset_len (1)
#define fase_power_down_len (1)
#define work_state_len (1)
#define work_state_len (1)
#define work_state_name "work_state"
#define work_mode_name "work_mode"
#define dir_name "dir"
#define control_mode_name "control_mode"
#define hand_brake_name "hand_brake"
#define brake_name "brake"
#define acceleratur_name "acceleratur"
#define gear_name "gear"
#define demand_torque_low_name "demand_torque_low"
#define demand_torque_high_name "demand_torque_high"
#define demand_speed_low_name "demand_speed_low"
#define demand_speed_middle_name "demand_speed_middle"
#define demand_speed_high_name "demand_speed_high"
#define reset_name "reset"
#define fase_power_down_name "fase_power_down"
#define work_state_name "work_state"
const STRUCT_PUB_CONF ctrl_struct = {
	.field_num = 16,
	.field_pro = {
		{.field_len = work_state_len, .field_name = work_state_name},
		{.field_len = work_mode_len, .field_name = work_mode_name},
		{.field_len = dir_len, .field_name = dir_name},
		{.field_len = control_mode_len, .field_name = control_mode_name},
		{.field_len = hand_brake_len, .field_name = hand_brake_name},
		{.field_len = brake_len, .field_name = brake_name},
		{.field_len = acceleratur_len, .field_name = acceleratur_name},
		{.field_len = gear_len, .field_name = gear_name},
		{.field_len = demand_torque_low_len, .field_name = demand_torque_low_name},
		{.field_len = demand_torque_high_len, .field_name = demand_torque_high_name},
		{.field_len = demand_speed_low_len, .field_name = demand_speed_low_name},
		{.field_len = demand_speed_middle_len, .field_name = demand_speed_middle_name},
		{.field_len = demand_speed_high_len, .field_name = demand_speed_high_name},
		{.field_len = reset_len, .field_name = reset_name},
		{.field_len = fase_power_down_len, .field_name = fase_power_down_name},
		{.field_len = work_state_len, .field_name = work_state_name},
	},
};
#endif

#endif /* INCLUDE_DRV_GREEN_RUN_H_ */

