/*
 * angle-speed-ctrl.c
 *
 *  Created on: 2023Äê11ÔÂ8ÈÕ
 *      Author: wangyanyu
 */

#include <math.h>
#include <assert.h>
#include "sdk_project_config.h"
#include "util.h"
#include "state-machine.h"
#include "drv-keya-1t1.h"
#include "enc-oid.h"
#include "angle-speed-ctrl.h"
#include "uart-remoter.h"


static float CUR_ANGLE[ANGLE_SPEED_CTRL_WHEEL_CNT];
static float NEXT_ANGLE[ANGLE_SPEED_CTRL_WHEEL_CNT];
static float CUR_SPEED[ANGLE_SPEED_CTRL_WHEEL_CNT];
static float NEXT_SPEED[ANGLE_SPEED_CTRL_WHEEL_CNT];
static int32_t CUR_MOTOR_SPEED[ANGLE_SPEED_CTRL_MOTOR_CNT];
static int32_t NEXT_MOTOR_SPEED[ANGLE_SPEED_CTRL_MOTOR_CNT];

static bool ANGLE_SPEED_CTRL_INIT_FLAG = false;

angle_speed_ctrl ANGLE_SPEED_CTRL;

void angle_speed_ctrl_init()
{
	angle_speed_ctrl *ctrl = &ANGLE_SPEED_CTRL;
	ctrl->wheel_cnt = ANGLE_SPEED_CTRL_WHEEL_CNT;
	ctrl->cur_angle = CUR_ANGLE;
	ctrl->next_angle = NEXT_ANGLE;
	ctrl->cur_speed = CUR_SPEED;
	ctrl->next_speed = NEXT_SPEED;
	ctrl->cur_motor_speed = CUR_MOTOR_SPEED;
	ctrl->next_motor_speed = NEXT_MOTOR_SPEED;
	ctrl->get_state = state_machine_get_state;
	ctrl->set_motor_speed = keya_send_speed;
	ctrl->get_speed = keya_get_speed;
	ctrl->get_angle = enc_oid_get_degree;
	ctrl->motor_speed_max = MOTOR_MAX_SPEED;
	ctrl->motor_cnt = MOTOR_CNT;
	ctrl->get_target = uart_remoter_get_arg;
}

// motor speed trans to wheel speed
static void angel_speed_ctrl_speed_normailzation(angle_speed_ctrl *ctrl)
{
	assert(ctrl != NULL);
	// avg of diff motor speed
	float factor = (ctrl->motor_speed_max * 2);
	for(int i = 0; i < ctrl->wheel_cnt; i++) {
		ctrl->cur_speed[i] = (ctrl->cur_motor_speed[i * 2] + ctrl->cur_motor_speed[i * 2 + 1]) / factor;
	}
}

void angle_speed_ctrl_update()
{
	State state;
	angle_speed_ctrl *ctrl;
	float temp_angle;

	if(ANGLE_SPEED_CTRL_INIT_FLAG == false) {
		angle_speed_ctrl_init();
		ANGLE_SPEED_CTRL_INIT_FLAG = true;
	}

	ctrl = &ANGLE_SPEED_CTRL;

	state = ctrl->get_state();
	ctrl->get_speed(ctrl->cur_motor_speed, ctrl->motor_cnt);
	ctrl->get_angle(ctrl->cur_angle, ctrl->wheel_cnt);
	ctrl->get_target(&ctrl->target_angle, &ctrl->target_speed);

	if(state == start || state == establish) {
		return;
	}

	if(state == fault || state == halt) {
		memset(ctrl->next_motor_speed, 0, ctrl->motor_cnt);
		// speed down wheel as fast as possible
		ctrl->set_motor_speed(ctrl->next_motor_speed, ctrl->motor_cnt);
//		ctrl->target_speed = 0;
	}

	if(state != operate) {
		return;
	}
	// must in operate state
	// angle update

	angel_speed_ctrl_speed_normailzation(ctrl);
	angle_speed_ctrl_calc(ctrl);
//	angel_speed_ctrl_speed_denormailzation(ctrl);
	ctrl->set_motor_speed(ctrl->next_motor_speed, ctrl->motor_cnt);

}

// wheel speed to motor speed
void angle_speed_ctrl_calc(angle_speed_ctrl *ctrl)
{
	assert(ctrl != NULL);
	float omega;
	float temp_l;
	float cur_center_l; // front axle center L
	float next_center_l; // front axle center L
	float temp_r; // fist wheel instantaneous radius
	float cur_center_radius; // front axle center instantaneous radius
	float next_center_radius;
	float wheel_x[ANGLE_SPEED_CTRL_WHEEL_CNT];
	float angle_adjust_speed[ANGLE_SPEED_CTRL_WHEEL_CNT]; // speed for angle adjust
	float next_radius[ANGLE_SPEED_CTRL_WHEEL_CNT];

	// first wheel L
	temp_l = ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / (tan(ctrl->cur_angle[0]));
	cur_center_l = temp_l - (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);

	// front axle center next angle
	ctrl->cur_front_axle_center_angle = atan(ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / cur_center_l);
	ctrl->next_front_axle_center_angle = (ctrl->target_angle - ctrl->cur_front_axle_center_angle) * ANGLE_SPPED_CTRL_ANGLE_P;

	if(abs(ctrl->cur_front_axle_center_angle) > 1 ||  abs(ctrl->next_front_axle_center_angle) > 1) {
		// turn mode limit speed for omega
		ctrl->target_speed *= (1 - ANGLE_SPEED_CTRL_OMEGA_MAX); // save some speed for angle;
	}
	// front axle center next speed
	temp_r = temp_l * cos(ctrl->cur_angle[0]);
	cur_center_radius = cur_center_l * cos(ctrl->cur_front_axle_center_angle);
	ctrl->cur_front_axle_center_speed = ctrl->cur_speed[0] * cur_center_radius / temp_r;
	ctrl->next_front_axle_center_speed = (ctrl->target_speed - ctrl->cur_front_axle_center_speed) * ANGLE_SPEED_CTRL_SPEED_P;

	// front axle center next radius
	next_center_radius = ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / sin(ctrl->next_front_axle_center_angle);
	next_center_l = next_center_radius * cos(ctrl->next_front_axle_center_angle);

	// distance between wheel and instantaneous
	wheel_x[0] = next_center_l + (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);
	wheel_x[1] = next_center_l - (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);
	wheel_x[2] = next_center_l + (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);
	wheel_x[3] = next_center_l - (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);

	omega = ctrl->next_front_axle_center_speed / next_center_radius;

	for(int i = 0; i < ctrl->wheel_cnt; i++) {
		ctrl->next_angle[i] = tan(ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / wheel_x[i]);
		next_radius[i] = ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / sin(ctrl->next_angle[i]);
		ctrl->next_speed[i] = next_radius[i] * omega;
		angle_adjust_speed[i] = ANGLE_SPEED_CTRL_OMEGA_MAX * (ctrl->next_angle[i] - ctrl->cur_angle[i]) / (180);
		ctrl->next_motor_speed[2 * i] = MOTOR_MAX_SPEED * ((next_radius[i] + ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega + angle_adjust_speed[i]);
		ctrl->next_motor_speed[2 * i + 1] = MOTOR_MAX_SPEED * ((next_radius[i] - ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega - angle_adjust_speed[i]);
	}
#if 0
	ctrl->next_angle[0] = tan(ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / wheel_x[0]);
	ctrl->next_angle[1] = tan(ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / wheel_x[1]);
	ctrl->next_angle[2] = tan(ANGLE_SPPED_CTRL_AXLE_BACK_CENTER_DISTANCE / wheel_x[2]);
	ctrl->next_angle[3] = tan(ANGLE_SPPED_CTRL_AXLE_BACK_CENTER_DISTANCE / wheel_x[3]);

	next_radius[0] = ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / sin(ctrl->next_angle[0]);
	next_radius[1] = ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / sin(ctrl->next_angle[1]);
	next_radius[2] = ANGLE_SPPED_CTRL_AXLE_BACK_CENTER_DISTANCE / sin(ctrl->next_angle[2]);
	next_radius[3] = ANGLE_SPPED_CTRL_AXLE_BACK_CENTER_DISTANCE / sin(ctrl->next_angle[3]);

	ctrl->next_speed[0] = next_radius[0] * omega;
	ctrl->next_speed[1] = next_radius[1] * omega;
	ctrl->next_speed[2] = next_radius[2] * omega;
	ctrl->next_speed[3] = next_radius[3] * omega;

	angle_adjust_speed[0] = ANGLE_SPEED_CTRL_OMEGA_MAX * (DEG_RAD(ctrl->next_angle[0] - ctrl->cur_angle[0])) / (PI);
	angle_adjust_speed[1] = ANGLE_SPEED_CTRL_OMEGA_MAX * (DEG_RAD(ctrl->next_angle[1] - ctrl->cur_angle[1])) / (PI);
	angle_adjust_speed[2] = ANGLE_SPEED_CTRL_OMEGA_MAX * (DEG_RAD(ctrl->next_angle[2] - ctrl->cur_angle[2])) / (PI);
	angle_adjust_speed[3] = ANGLE_SPEED_CTRL_OMEGA_MAX * (DEG_RAD(ctrl->next_angle[3] - ctrl->cur_angle[3])) / (PI);

	ctrl->next_motor_speed[0] = MOTOR_MAX_SPEED * ((next_radius[0] + ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega + angle_adjust_speed[0]);
	ctrl->next_motor_speed[1] = MOTOR_MAX_SPEED * ((next_radius[0] - ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega - angle_adjust_speed[0]);
	ctrl->next_motor_speed[2] = MOTOR_MAX_SPEED * ((next_radius[1] + ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega + angle_adjust_speed[1]);
	ctrl->next_motor_speed[3] = MOTOR_MAX_SPEED * ((next_radius[1] - ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega - angle_adjust_speed[1]);
	ctrl->next_motor_speed[4] = MOTOR_MAX_SPEED * ((next_radius[2] + ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega + angle_adjust_speed[2]);
	ctrl->next_motor_speed[5] = MOTOR_MAX_SPEED * ((next_radius[2] - ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega - angle_adjust_speed[2]);
	ctrl->next_motor_speed[6] = MOTOR_MAX_SPEED * ((next_radius[3] + ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega + angle_adjust_speed[3]);
	ctrl->next_motor_speed[7] = MOTOR_MAX_SPEED * ((next_radius[3] - ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega - angle_adjust_speed[3]);
#endif
}


#if 0
// wheel speed trans to motor speed
static void angel_speed_ctrl_speed_denormailzation(angle_speed_ctrl *ctrl)
{
	float temp_omega; //

	for(int i = 0; i < ctrl->wheel_cnt; i++) {
		// omega 0 ~ ANGLE_SPEED_CTRL_OMEGA_MAX
		temp_omega = ANGLE_SPEED_CTRL_OMEGA_MAX * (DEG_RAD(ctrl->next_angle[i] - ctrl->cur_angle[i])) / (PI);
		ctrl->next_motor_speed[2 * i] += ctrl->motor_speed_max * (temp_omega / 2);
		ctrl->next_motor_speed[2 * i + 1] += (-1) * ctrl->motor_speed_max * (temp_omega / 2); // wheel's motor have opposite speed
	}

}
#endif
