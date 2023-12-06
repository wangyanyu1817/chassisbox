/*
 * angle-speed-ctrl.c
 *
 *  Created on: 2023Äê11ÔÂ8ÈÕ
 *      Author: wangyanyu
 */

#include <math.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "sdk_project_config.h"
#include "util.h"
#include "state-machine.h"
#include "drv-keya-1t1.h"
#include "enc-oid.h"
#include "angle-speed-ctrl.h"
#include "uart-remoter.h"
#include "log.h"


static float CUR_ANGLE[ANGLE_SPEED_CTRL_WHEEL_CNT];
static float NEXT_ANGLE[ANGLE_SPEED_CTRL_WHEEL_CNT];
static float CUR_SPEED[ANGLE_SPEED_CTRL_WHEEL_CNT];
static float NEXT_SPEED[ANGLE_SPEED_CTRL_WHEEL_CNT];
static float ANGLE_DIR[ANGLE_SPEED_CTRL_WHEEL_CNT] = {1, 1, -1, -1};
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
		ctrl->cur_speed[i] = (-ctrl->cur_motor_speed[i * 2] + ctrl->cur_motor_speed[i * 2 + 1]) / factor;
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

	if(state == start || state == establish) {
		return;
	}

	state = ctrl->get_state();
	ctrl->get_speed(ctrl->cur_motor_speed, ctrl->motor_cnt);
	ctrl->get_angle(ctrl->cur_angle, ctrl->wheel_cnt);
	ctrl->get_target( &ctrl->target_speed, &ctrl->target_angle);
#if 0
	log_printf("target speed angle:\r\n");
	log_print_float(ctrl->target_speed);
	log_print_float(ctrl->target_angle);
	log_printf("\r\n");
#endif
#if 0
	log_printf("cur_motor_speed = \r\n");
	for(uint8_t i = 0; i < ctrl->motor_cnt; i++) {
		log_printf(" %d ", ctrl->cur_motor_speed[i]);
	}
	log_printf("\r\n");
#endif
#if 0
	log_printf("\r\n");
	log_printf("cur_angle = \r\n");
	for(uint8_t i = 0; i < ctrl->wheel_cnt; i++) {
		log_print_float(ctrl->cur_angle[i]);
	}
	log_printf("\r\n");
#endif
//	log_printf("state = %d\r\n", state);
	if(state != operate) {
		memset(ctrl->next_motor_speed, 0, ctrl->motor_cnt * sizeof(int));
		// speed down wheel as fast as possible
		ctrl->set_motor_speed(ctrl->next_motor_speed, ctrl->motor_cnt);
		return;
	}
	// must in operate state
	// angle update
//	angel_speed_ctrl_speed_normailzation(ctrl);
	angle_speed_ctrl_calc(ctrl);
#if 0
	log_printf("next speed = \r\n");
	for(uint8_t i = 0; i < ctrl->motor_cnt; i++) {
		log_print_float(ctrl->next_speed[i]);
	}
	log_printf("\r\n");
#endif
#if 0
	log_printf("next motor speed = \r\n");
	for(uint8_t i = 0; i < ctrl->motor_cnt; i++) {
		log_printf(" %d ", ctrl->next_motor_speed[i]);
	}
	log_printf("\r\n");
#endif
//	memset(ctrl->next_motor_speed, 0, ctrl->motor_cnt);
//	ctrl->set_motor_speed(ctrl->next_motor_speed, ctrl->motor_cnt);

}

// wheel speed to motor speed
static void angle_speed_ctrl_calc(angle_speed_ctrl *ctrl)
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

	float cur_angle[ANGLE_SPEED_CTRL_WHEEL_CNT]; // rad
	float cur_speed[ANGLE_SPEED_CTRL_WHEEL_CNT]; // rad
	float next_speed[ANGLE_SPEED_CTRL_WHEEL_CNT];
	float next_target_speed[ANGLE_SPEED_CTRL_WHEEL_CNT];
	float next_target_angle[ANGLE_SPEED_CTRL_WHEEL_CNT];
	float next_angle[ANGLE_SPEED_CTRL_WHEEL_CNT];
	int32_t next_motor_speed[ANGLE_SPEED_CTRL_MOTOR_CNT] = {0};

	float temp;
	float target_speed, target_angle;
	float factor = (MOTOR_MAX_SPEED * 2);
	uint32_t angle_not_ready = 0; // 32 wheels max

//	target_angle = ANGLE_RAD(ctrl->target_angle) * ANGLE_SPPED_CTRL_ANGLE_MAX;
	target_angle = ctrl->target_angle / 2;
	target_speed = ctrl->target_speed;

	for(uint8_t i = 0; i < ANGLE_SPEED_CTRL_WHEEL_CNT; i++) {
		cur_angle[i] = ANGLE_RAD(ctrl->cur_angle[i]);
		cur_speed[i] = (-ctrl->cur_motor_speed[i * 2] + ctrl->cur_motor_speed[i * 2 + 1]) / factor;
	}

	// first wheel L
	temp_l = ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / (tanf(cur_angle[0]));
	cur_center_l = temp_l - (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);

	// front axle center next angle
	ctrl->cur_front_axle_center_angle = atanf(ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / cur_center_l);
	ctrl->last_front_axle_center_angle_diff[2] = ctrl->last_front_axle_center_angle_diff[1];
	ctrl->last_front_axle_center_angle_diff[1] = ctrl->last_front_axle_center_angle_diff[0];
	ctrl->last_front_axle_center_angle_diff[0] = (target_angle - ctrl->cur_front_axle_center_angle);
	temp = (ctrl->last_front_axle_center_angle_diff[0] + ctrl->last_front_axle_center_angle_diff[1] + ctrl->last_front_axle_center_angle_diff[2]) * ANGLE_SPPED_CTRL_ANGLE_I;
	ctrl->next_front_axle_center_angle = ctrl->cur_front_axle_center_angle + (target_angle - ctrl->cur_front_axle_center_angle) * ANGLE_SPPED_CTRL_ANGLE_P + (temp);

	// front axle center next speed
	temp_r = temp_l / cosf(cur_angle[0]);
	cur_center_radius = cur_center_l / cosf(ctrl->cur_front_axle_center_angle);
	ctrl->cur_front_axle_center_speed = cur_speed[0] * cur_center_radius / temp_r;

	ctrl->last_front_axle_center_speed_diff[2] = ctrl->last_front_axle_center_speed_diff[1];
	ctrl->last_front_axle_center_speed_diff[1] = ctrl->last_front_axle_center_speed_diff[0];
	ctrl->last_front_axle_center_speed_diff[0] = ctrl->target_speed - ctrl->cur_front_axle_center_speed;
	temp = (ctrl->last_front_axle_center_speed_diff[1] + ctrl->last_front_axle_center_speed_diff[2] + ctrl->last_front_axle_center_speed_diff[0]) * ANGLE_SPEED_CTRL_SPEED_I;
	ctrl->next_front_axle_center_speed = ctrl->cur_front_axle_center_speed + (ctrl->last_front_axle_center_speed_diff[0]) * ANGLE_SPEED_CTRL_SPEED_P + temp;

	// front axle center next radius
	next_center_radius = ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / sinf(ctrl->next_front_axle_center_angle);
	next_center_l = next_center_radius * cosf(ctrl->next_front_axle_center_angle);

	// distance between wheel and instantaneous
	wheel_x[0] = next_center_l + (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);
	wheel_x[1] = next_center_l - (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);
	wheel_x[2] = next_center_l + (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);
	wheel_x[3] = next_center_l - (ANGLE_SPPED_CTRL_WHEELS_DISTANCE / 2);

	omega = ctrl->next_front_axle_center_speed / next_center_radius;

	for(uint8_t i = 0; i < ctrl->wheel_cnt; i++) {
		next_target_angle[i] = atanf(ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / wheel_x[i] );
		if(fabsf(fabsf(next_target_angle[i]) - fabsf(cur_angle[i])) > ANGLE_SPEED_CTRL_ANGLE_READY_MAX) {
			angle_not_ready |= (1 << i);
		}
		next_radius[i] = ANGLE_SPEED_CTRL_AXLE_FRONT_CENTER_DISTANCE / sin(next_target_angle[i]);
		next_target_speed[i] = next_radius[i] * omega;
	}
	for(uint8_t i = 0; i < ctrl->wheel_cnt; i++) {
		if(angle_not_ready != 0) {
			if(((angle_not_ready >> i) & (0x1)) != 0) { // wait to angle ready
				temp = fabsf(ctrl->target_speed) * (next_target_angle[i] - cur_angle[i]) / ANGLE_SPEED_CTRL_ANGLE_ADJUST_SPEED_MAX;
				next_motor_speed[2 * i] = (int)round(MOTOR_MAX_SPEED * (temp));
				next_motor_speed[2 * i + 1] = (int)round(MOTOR_MAX_SPEED * (temp)); // temp max 0.5, incase angle adjust speed too fast
			} else { // just control angle
				next_motor_speed[2 * i] = 0;
				next_motor_speed[2 * i + 1] = 0;
			}
		} else {
//			angle_adjust_speed[i] = ANGLE_SPEED_CTRL_OMEGA_MAX * (next_target_angle[i] - cur_angle[i]) * ANGLE_DIR[i];
			angle_adjust_speed[i] = ANGLE_SPEED_CTRL_OMEGA_MAX * (next_target_angle[i] - cur_angle[i]);
			temp = (next_radius[i] + ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega - angle_adjust_speed[i];
			next_motor_speed[2 * i] = -(int)round(MOTOR_MAX_SPEED * (temp));
			temp = (next_radius[i] - ANGLE_SPEED_CTRL_MOTOR_DISTANCE / 2) * omega + angle_adjust_speed[i];
			next_motor_speed[2 * i + 1] = (int)round(MOTOR_MAX_SPEED * (temp));
		}
	}
	memcpy(ctrl->next_speed, next_speed, ANGLE_SPEED_CTRL_WHEEL_CNT * sizeof(float));
	memcpy(ctrl->next_angle, next_angle, ANGLE_SPEED_CTRL_WHEEL_CNT * sizeof(float));
	memcpy(ctrl->next_motor_speed, next_motor_speed, ANGLE_SPEED_CTRL_MOTOR_CNT * sizeof(int32_t));
//	ctrl->last_front_axle_center_angle[2] = ctrl->last_front_axle_center_angle[1];
//	ctrl->last_front_axle_center_angle[1] = ctrl->last_front_axle_center_angle[0];
//	ctrl->last_front_axle_center_angle[0] = ctrl->cur_front_axle_center_angle;
//	ctrl->last_front_axle_center_speed[2] = ctrl->last_front_axle_center_speed[1];
//	ctrl->last_front_axle_center_speed[1] = ctrl->last_front_axle_center_speed[0];
//	ctrl->last_front_axle_center_speed[0] = ctrl->cur_front_axle_center_speed;
//	log_printf("omega = \r\n");
//	log_print_float(omega);
//	log_printf("\r\n");
//
//	log_printf("angle_adjust_speed = \r\n");
//	for(uint8_t i = 0; i < ctrl->motor_cnt; i++) {
//		log_print_float(angle_adjust_speed[i]);
//	}
//	log_printf("\r\n");
//	log_printf("next speed: ");
//	for(uint8_t i = 0; i < ctrl->motor_cnt; i++) {
//		log_printf("%d ",ctrl->next_motor_speed[i]);
//	}
//	log_printf("\r\n");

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
