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

#define ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE (2.0f)
//#define ANGLE_SPPED_CTRL_AXLE_BACK_CENTER_DISTANCE (2.0f) // 前后一样长
#define ANGLE_SPPED_CTRL_WHEEL_DIAMETER (0.4f)

#define ANGLE_SPPED_CTRL_WHEELS_DISTANCE (2.0f)
#define ANGLE_SPPED_CTRL_ANGLE_MAX (45f)
#define ANGLE_SPPED_CTRL_ANGLE_P (0.1f)
#define ANGLE_SPEED_CTRL_SPEED_P (0.1)
#define ANGLE_SPEED_CTRL_OMEGA_MAX (0.1) // 0 ~ 1
//#define ANGLE_SPPED_CTRL_SPEED_MAX (10)
#define ANGLE_SPEED_CTRL_MOTOR_DISTANCE (0.5f)

#define PI (3.1415926f)
#define MIN(a, b) ((a >= b) ? b : a)

#define ANGLE_SPEED_CTRL_WHEEL_CNT (4)
#define ANGLE_SPEED_CTRL_MOTOR_CNT (8)

#define ANGLE_SPEED_CTRL_UPDATE_MS (5U)

typedef struct {
	float target_angle;
	float target_speed;
	float cur_front_axle_center_angle;
	float next_front_axle_center_angle;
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
	void (*get_speed)(float speed[], uint8_t cnt);
	void (*set_motor_speed)(uint32_t motor_speed[], uint8_t cnt);
}angle_speed_ctrl;

void angle_speed_ctrl_init();
void angle_speed_ctrl_update();
#endif /* INCLUDE_ANGLE_SPEED_CTRL_H_ */
