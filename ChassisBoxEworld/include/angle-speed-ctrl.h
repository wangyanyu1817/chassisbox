/*
 * angle-speed-ctrl.h
 *
 *  Created on: 2023年11月8日
 *      Author: wangyanyu
 */

#ifndef INCLUDE_ANGLE_SPEED_CTRL_H_
#define INCLUDE_ANGLE_SPEED_CTRL_H_


#define ANGLE_SPEED_CTRL_ACCELERATION (1f)
#define ANGLE_SPEED_CTRL_DECELERATION (1f)

#define ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE (0.93f)
//#define ANGLE_SPPED_CTRL_AXLE_BACK_CENTER_DISTANCE (2.0f) // 前后一样长
#define ANGLE_SPPED_CTRL_WHEEL_DIAMETER (0.4f)

#define ANGLE_SPPED_CTRL_WHEELS_DISTANCE (0.99f)
#define ANGLE_SPPED_CTRL_ANGLE_MAX (30.0)
#define ANGLE_SPPED_CTRL_ANGLE_P (0.25f)
#define ANGLE_SPPED_CTRL_ANGLE_I (0.002f)

#define ANGLE_SPEED_CTRL_SPEED_P (0.15f)
#define ANGLE_SPEED_CTRL_SPEED_I (0.002f)

#define ANGLE_SPEED_CTRL_OMEGA_MAX (1) // 0 ~ 1
//#define ANGLE_SPPED_CTRL_SPEED_MAX (10)
#define ANGLE_SPEED_CTRL_MOTOR_DISTANCE (0.5f)

#define ANGLE_SPEED_CTRL_ANGLE_READY_MAX (0.19634f) // 5 deg to rad
#define ANGLE_SPEED_CTRL_ANGLE_ADJUST_SPEED_MAX (1.5707f) // 90 deg ~ 1500 motor adjust speed

//#define PI (3.1415926f)
#define PI (acos(-1))

#define ANGLE_RAD(angle) ( angle / 180 * PI)
#define RAD_ANGLE(rad) (rad / PI * 180)
#define MIN(a, b) ((a >= b) ? b : a)

#define ANGLE_SPEED_CTRL_WHEEL_CNT (4)
#define ANGLE_SPEED_CTRL_MOTOR_CNT (8)

#define ANGLE_SPEED_CTRL_UPDATE_MS (3U)

typedef struct {
	float target_angle;
	float target_speed;
	float last_front_axle_center_angle_diff[3];
	float cur_front_axle_center_angle;
	float next_front_axle_center_angle;
	float last_front_axle_center_speed_diff[3];
	float cur_front_axle_center_speed;
	float next_front_axle_center_speed;

	uint8_t wheel_cnt;
	float *cur_angle;  // deg
	float *next_angle;
	float *cur_speed;  // m/s
	float *next_speed;

	uint8_t motor_cnt;
	int32_t motor_speed_max;
	int32_t *cur_motor_speed;
	int32_t *next_motor_speed;

	State (*get_state)();
	void (*get_target)(float *angle, float *speed);
	void (*get_angle)(float angle[], uint8_t cnt);
	void (*get_speed)(int32_t speed[], uint8_t cnt);
	void (*set_motor_speed)(int32_t motor_speed[], uint8_t cnt);
}angle_speed_ctrl;

void angle_speed_ctrl_init();
void angle_speed_ctrl_update();

static void angle_speed_ctrl_calc(angle_speed_ctrl *ctrl);
static void angel_speed_ctrl_speed_normailzation(angle_speed_ctrl *ctrl);
#endif /* INCLUDE_ANGLE_SPEED_CTRL_H_ */
