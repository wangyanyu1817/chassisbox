/*
 * drv-green-tran.c
 * ?????????can????
 *  Created on: 2023??10??18??
 *      Author: wangyanyu
 */
#include <string.h>
#include "errcode.h"
#include "util.h"
#include "sdk_project_config.h"

#include "can-mailbox.h"

#include "drv-green-tran.h"

green_tran_t GREEN_TRAN[GREEN_TRAN_INSTANCE_CNT];

const uint32_t GREEN_TRAN_TIMEOUT_MS = 100; // online time in ms


void green_tran_can_recv_ctrl_set(flexcan_msgbuff_t *msg, green_tran_cmd_ctrl_t cmd, void *value)
{
    if (msg = NULL || value == NULL)
    {
        return;
    }
    green_tran_ctrl_t *frame = (green_tran_ctrl_t *)msg->data;
    switch (cmd)
    {
    // // just set to inner if bool or option value
    // case enable:
    //     if(*(uint8_t)value == GREEN_TRAN_CAN_ARG_ENABLE_ENABLE) {
    //         frame->inner.enable = GREEN_TRAN_CAN_ARG_ENABLE_ENABLE;
    //     } else {
    //         frame->inner.enable = GREEN_TRAN_CAN_ARG_ENABLE_DISABLE;
    //     }
    //     break;
    case power_limit:
        if (*(uint8_t*)value <= GREEN_TRAN_CAN_ARG_POWER_LIMIT_MAX && *(uint8_t *)value >= GREEN_TRAN_CAN_ARG_POWER_LIMIT_MIN)
        {
            frame->inner.power_limit = *(uint8_t *)value;
        }
        else
        {
            frame->inner.power_limit = GREEN_TRAN_CAN_ARG_POWER_LIMIT_MIN;
        }
        break;
    case demand_torque:
        if (*(int16_t*)value <= GREEN_TRAN_CAN_ARG_DEMAND_TORQUE_MAX && *(int16_t *)value >= GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_GENERATE_MODE_MIN)
        {
            frame->inner.demand_torque_low = (*(int16_t *)value & 0xff);
            frame->inner.demand_torque_high = ((*(int16_t *)value >> 8) & 0xff);
        }
        else
        {
            frame->inner.demand_torque_low = 0;
            frame->inner.demand_torque_high = 0;
        }
        break;
    case demand_speed:
        if (*(int16_t*)value <= GREEN_TRAN_CAN_ARG_DEMAND_SPEED_MAX && *(int16_t *)value >= GREEN_TRAN_CAN_ARG_DEMAND_SPEED_MIN)
        {
            frame->inner.demand_speed_low = (*(int16_t *)value & 0xff);
            frame->inner.demand_speed_high = ((*(int16_t *)value >> 8) & 0xff);
        }
        else
        {
            frame->inner.demand_speed_low = 0;
            frame->inner.demand_speed_high = 0;
        }
        break;
    default:
        break;
    }
}

void green_tran_can_recv_motion_get(flexcan_msgbuff_t *msg, green_tran_cmd_motion_t cmd, void *value)
{
    if (msg == NULL || value == NULL)
    {
        return;
    }
    green_tran_motion_t *frame = (green_tran_motion_t *)msg->data;
    switch (cmd)
    {
    case motor_speed:
        *(uint16_t *)value = (frame->inner.motor_speed_high << 8) && (frame->inner.motor_speed_low);
        break;
    case motor_torque:
        *(uint16_t *)value = (frame->inner.motor_torque_high << 8) && (frame->inner.motor_torque_low);
        break;
    case ipu_current:
        *(uint16_t *)value = (frame->inner.ipu_current_high << 8) && (frame->inner.ipu_current_low);
        break;
    default:
        break;
    }
}
void green_tran_can_recv_dev_get(flexcan_msgbuff_t *msg, green_tran_cmd_dev_t cmd, void *value)
{
    if (msg == NULL || value == NULL)
    {
        return;
    }
    green_tran_dev_t *frame = (green_tran_dev_t *)msg->data;
    switch (cmd)
    {
    case ipu_voltage:
        *(uint16_t *)value = (frame->inner.ipu_voltage_high << 8) && (frame->inner.ipu_voltage_low);
        break;
    case torque_limit_drive_mode:
        *(uint16_t *)value = ((frame->inner.torque_limit_drive_mode_high & 0x0f) << 8) && (frame->inner.torque_limit_drive_mode_low);
        break;
    case torque_limit_generate_mode:
        *(uint16_t *)value = (frame->inner.torque_limit_generate_mode_high << 8) && ((frame->inner.torque_limit_generate_mode_low >> 4) & 0x0f);
        break;

    default:
        break;
    }
}
green_tran_t *green_tran_find_ins(uint32_t addr)
{
    uint32_t temp_addr;
    temp_addr = addr & 0xf;
    if(temp_addr >= GREEN_TRAN_INSTANCE_CNT) {
        return NULL;
    }
    return &GREEN_TRAN[temp_addr];
}
void green_tran_config()
{
    for(uint8_t i = 0; i < GREEN_TRAN_INSTANCE_CNT; i++) {
        GREEN_TRAN[i].config.addr = i;
        GREEN_TRAN[i].config.timeout_ms = GREEN_TRAN_CAN_TIMEOUT_MS;
    }
}
void green_tran_callback(flexcan_msgbuff_t *msg)
{
    green_tran_t *instance = NULL;
    instance = green_tran_find_ins(msg->msgId);
    if(msg == NULL || instance == NULL) {
        return ;
    }
    instance->state.tick_overflow = (instance->state.tick_cnt > OSIF_GetMilliseconds() + GREEN_TRAN_TIMEOUT_MS) ? (1) : (0);
    instance->state.tick_cnt = OSIF_GetMilliseconds() + GREEN_TRAN_TIMEOUT_MS;

    instance->state.online = GREEN_TRAN_STAT_ONLINE_ENABLE;
    if((msg->msgId & ~0xfU) == GREEN_TRAN_CAN_ID_STAT1) {
    	memcpy(instance->motion_can.out, msg->data, GREEN_TRAN_CAN_FRAME_LEN);
    } else if ((msg->msgId & ~0xfU) == GREEN_TRAN_CAN_ID_STAT2) {
    	memcpy(instance->dev_can.out, msg->data, GREEN_TRAN_CAN_FRAME_LEN);
    }else if ((msg->msgId & ~0xfU) == GREEN_TRAN_CAN_ID_ERR) {
    	memcpy(instance->fail_can.out, msg->data, GREEN_TRAN_CAN_FRAME_LEN);
//    }else if (msgId->id & ~0xf == GREEN_TRAN_CAN_ID_VER) {
//    	memcpy(instance->fail_can.out, msg->data, GREEN_TRAN_CAN_FRAME_LEN);
    }else {

    }

}
#if 0
void green_tran_motion_callback(can_message_t *msg)
{
    green_tran_t *instance = NULL;
    instance = green_tran_find_ins(msg->id);
    if(msg == NULL || instance == NULL) {
        return ;
    }
    memcpy(instance->motion_can.out, msg->data, GREEN_TRAN_CAN_FRAME_LEN);
    instance->state.online = GREEN_TRAN_STAT_ONLINE_ENABLE;
}
void green_tran_dev_callback(can_message_t *msg)
{
    green_tran_t *instance = NULL;
    instance = green_tran_find_ins(msg->id);
    if(msg == NULL || instance == NULL) {
        return ;
    }
    memcpy(instance->dev_can.out, msg->data, GREEN_TRAN_CAN_FRAME_LEN);
    instance->state.online = GREEN_TRAN_STAT_ONLINE_ENABLE;
}
void green_tran_fail_callback(can_message_t *msg)
{
    green_tran_t *instance = NULL;
    instance = green_tran_find_ins(msg->id);
    if(msg == NULL || instance == NULL) {
        return ;
    }
    memcpy(instance->fail_can.out, msg->data, GREEN_TRAN_CAN_FRAME_LEN);
    instance->state.online = GREEN_TRAN_STAT_ONLINE_ENABLE;
}
#endif
uint8_t green_tran_is_brake()
{
    uint8_t brake_flag = 0;
    for(int i = 0; i < GREEN_TRAN_INSTANCE_CNT; i++) {
       if(GREEN_TRAN[i].ctrl_can.inner.brake_pedal == GREEN_TRAN_CAN_ARG_BRAKE_PEDAL_ENABLE) {
            brake_flag = 1;
            break;
       } 
       if(GREEN_TRAN[i].ctrl_can.inner.hand_brake == GREEN_TRAN_CAN_ARG_HAND_BRAKE_ENABLE) {
            brake_flag = 1;
            break;
       } 
    }
    return brake_flag;
}
uint8_t green_tran_is_fail()
{
    uint8_t fail_flag = 0;

    for(int i = 0; i < GREEN_TRAN_INSTANCE_CNT; i++) {
        if(GREEN_TRAN[i].fail_can.inner.level > GREEN_TRAN_CAN_ARG_DTC_LEVEL_MIN + 2) {
        	fail_flag = 1;
            break;
        }
    }
    return fail_flag;
}
void green_tran_modify_speed(int16_t speed_set[])
{
    uint8_t need_stop_flag = 0;
    int16_t speed_zero = 0;
    if(speed_set == NULL) {
        return ;
    }
    need_stop_flag = (green_tran_is_brake() || green_tran_is_fail()) ? (1) : (0);
     
    for(int i = 0; i < GREEN_TRAN_INSTANCE_CNT; i++) {
        if(need_stop_flag == 0) {
            green_tran_can_recv_ctrl_set(GREEN_TRAN[i].ctrl_can.out, demand_speed, speed_set + i);
        } else {
            green_tran_can_recv_ctrl_set(GREEN_TRAN[i].ctrl_can.out, demand_speed, &speed_zero);
        }
    }
}
void green_tran_modify_hand_brake(uint8_t enable)
{
    uint8_t flag;
    flag = ( enable == GREEN_TRAN_CAN_ARG_HAND_BRAKE_DISABLE ) ? GREEN_TRAN_CAN_ARG_HAND_BRAKE_DISABLE : GREEN_TRAN_CAN_ARG_HAND_BRAKE_ENABLE;
    for(int i = 0; i < GREEN_TRAN_INSTANCE_CNT; i++) {
        GREEN_TRAN[i].ctrl_can.inner.hand_brake = flag;
    }
}
void green_tran_send_ctrl(green_tran_t *instance) 
{

    static flexcan_data_info_t dataInfo =
    {
            .data_length = GREEN_TRAN_CAN_FRAME_LEN,
            .msg_id_type = FLEXCAN_MSG_ID_EXT,
    };
    uint32_t msg_id = GREEN_TRAN_CAN_ID_CTRL + instance->config.addr;
    uint8_t *data = instance->ctrl_can.out;

    /* Configure TX message buffer with index TX_MSG_ID and TX_MAILBOX*/
    FLEXCAN_DRV_ConfigTxMb(GREEN_TRAN_CAN_INS, GREEN_TRAN_CAN_TX_MAILBOX, &dataInfo, msg_id);

    /* Execute send non-blocking */
    FLEXCAN_DRV_SendBlocking(GREEN_TRAN_CAN_INS, GREEN_TRAN_CAN_TX_MAILBOX, &dataInfo, msg_id, data, GREEN_TRAN_CAN_TIMEOUT_MS);

}
void green_tran_update_once(green_tran_t *instance)
{
    Result_t result;

    if(instance == NULL) {
        return ;
    }
    if(instance->state.tick_overflow != 0) {
    	instance->state.online = (instance->state.tick_cnt + GREEN_TRAN_TIMEOUT_MS >= OSIF_GetMilliseconds() + GREEN_TRAN_TIMEOUT_MS) ? (true) : (false);
    } else {
    	instance->state.online = (instance->state.tick_cnt >= OSIF_GetMilliseconds()) ? (true) : (false);
    }

    if(instance->state.init_flag == 0) {
        log_printf("init green tran motor addr = %d ", instance->config.addr);
        result = green_tran_init(instance);
        if(result == SUCCESS) {
            instance->state.init_flag = 1;
        }
    }
    green_tran_send_ctrl(instance);
}
void green_tran_update()
{
	for(int i = 0; i < GREEN_TRAN_INSTANCE_CNT; i++) {
		green_tran_update_once(GREEN_TRAN + i);
	}
}
Result_t green_tran_init(green_tran_t *instance)
{
    Result_t result = SUCCESS;
    if(instance == NULL) {
        result = POINTER_NULL;
        return result;
    }
    green_tran_config(instance->config);
    instance->state.online = GREEN_TRAN_STAT_ONLINE_DISABLE;

    instance->ctrl_can.inner.control_mode = GREEN_TRAN_CAN_ARG_CTRL_MODE_TORQUE;
    instance->ctrl_can.inner.enable = GREEN_TRAN_CAN_ARG_ENABLE_ENABLE;

    return result;
}

void green_tran_print_ctrl(green_tran_ctrl_t *motor)
{
    printf("\
    enable = %d, \n\
    discharge = %d, \n\
    control_mode = %d, \n\
    gear = %d, \n\
    hand_brake = %d, \n\
    brake_pedal = %d, \n\
    power_limit = %d, \n\
    demand_torque = %d, \n\
    demand_speed = %d, \n\
    ",
           motor->inner.enable,
           motor->inner.discharge,
           motor->inner.control_mode,
           motor->inner.gear,
           motor->inner.hand_brake,
           motor->inner.brake_pedal,
           motor->inner.power_limit,
           motor->inner.demand_torque_high << 8 && motor->inner.demand_torque_low,
           motor->inner.demand_speed_high << 8 && motor->inner.demand_speed_low);
}
void green_tran_print_motion(green_tran_motion_t *motor)
{
    log_printf("\
    motor_speed = %d,\n\
    motor_torque = %d,\n\
    ipu_current = %d,\n\
    fail_grade = %d,\n\
    work_mode = %d,\n\
    ",
           motor->inner.motor_speed_high << 8 && motor->inner.motor_speed_low,
           motor->inner.motor_torque_high << 8 && motor->inner.motor_torque_low,
           motor->inner.ipu_current_high << 8 && motor->inner.ipu_current_low,
           motor->inner.fail_grade,
           motor->inner.work_mode);
}
void green_tran_print_dev(green_tran_dev_t *motor)
{
    log_printf("\
        motor_temperature = %d,\n\
        ipu_temperature = %d,\n\
        ipu_voltage_low = %d,\n\
        ipu_voltage_high = %d,\n\
        torque_limit_drive_mode_low = %d,\n\
        torque_limit_drive_mode_high = %d,\n\
        torque_limit_generate_mode_low = %d,\n\
        torque_limit_generate_mode_high = %d,\n\
        ",
           motor->inner.motor_temperature,
           motor->inner.ipu_temperature,
           motor->inner.ipu_voltage_low,
           motor->inner.ipu_voltage_high,
           motor->inner.torque_limit_drive_mode_low,
           motor->inner.torque_limit_drive_mode_high,
           motor->inner.torque_limit_generate_mode_low,
           motor->inner.torque_limit_generate_mode_high);
}

void green_tran_test_ctrl()
{
    green_tran_ctrl_t ctrl = {0};
    ctrl.inner.enable = GREEN_TRAN_CAN_ARG_ENABLE_ENABLE;
    assert(ctrl.inner.enable == (ctrl.out[0] & (0b1 << 0)));
    memset(&ctrl, 0, sizeof(green_tran_ctrl_t));

    ctrl.inner.discharge = GREEN_TRAN_CAN_ARG_DISCHARGE_ENABLE;
    assert(ctrl.inner.discharge == (ctrl.out[0] & (0b1 << 7)));
    memset(&ctrl, 0, sizeof(green_tran_ctrl_t));

    ctrl.inner.control_mode = GREEN_TRAN_CAN_ARG_CTRL_MODE_TORQUE;
    assert(ctrl.inner.control_mode == (ctrl.out[1] & (0b11 << 0)));
    memset(&ctrl, 0, sizeof(green_tran_ctrl_t));

    ctrl.inner.gear = GREEN_TRAN_CAN_ARG_GEAR_R;
    assert(ctrl.inner.gear == (ctrl.out[2] & (0b1111 << 0)));
    memset(&ctrl, 0, sizeof(green_tran_ctrl_t));

    ctrl.inner.hand_brake = GREEN_TRAN_CAN_ARG_HAND_BRAKE_ENABLE;
    assert(ctrl.inner.hand_brake == (ctrl.out[2] & (0b11 << 4)));
    memset(&ctrl, 0, sizeof(green_tran_ctrl_t));

    ctrl.inner.brake_pedal = GREEN_TRAN_CAN_ARG_BRAKE_PEDAL_ENABLE;
    assert(ctrl.inner.brake_pedal == (ctrl.out[2] & (0b11 << 6)));
    memset(&ctrl, 0, sizeof(green_tran_ctrl_t));

    ctrl.inner.power_limit = GREEN_TRAN_CAN_ARG_POWER_LIMIT_MAX;
    assert(ctrl.inner.power_limit == (ctrl.out[3]));
    memset(&ctrl, 0, sizeof(green_tran_ctrl_t));

    ctrl.inner.demand_torque_low = GREEN_TRAN_CAN_ARG_DEMAND_TORQUE_MIN & 0xff;
    ctrl.inner.demand_torque_high = (GREEN_TRAN_CAN_ARG_DEMAND_TORQUE_MIN >> 8) & 0xff;
    assert(ctrl.inner.demand_torque_low == (ctrl.out[4]));
    assert(ctrl.inner.demand_torque_high == (ctrl.out[5]));
    memset(&ctrl, 0, sizeof(green_tran_ctrl_t));

    ctrl.inner.demand_speed_low = GREEN_TRAN_CAN_ARG_DEMAND_TORQUE_MIN & 0xff;
    ctrl.inner.demand_speed_high = (GREEN_TRAN_CAN_ARG_DEMAND_TORQUE_MIN >> 8) & 0xff;
    assert(ctrl.inner.demand_speed_low == (ctrl.out[6]));
    assert(ctrl.inner.demand_speed_high == (ctrl.out[7]));
}

void green_tran_test_motion()
{
    green_tran_motion_t motion = {0};

    motion.inner.motor_speed_low = GREEN_TRAN_CAN_ARG_ENABLE_ENABLE;
    motion.inner.motor_speed_high = (GREEN_TRAN_CAN_ARG_ENABLE_ENABLE >> 8) & 0xff;
    assert(motion.inner.motor_speed_low == (motion.out[0]));
    assert(motion.inner.motor_speed_high == (motion.out[1]));
    memset(&motion.inner, 0, sizeof(green_tran_ctrl_t));

    motion.inner.motor_torque_low = GREEN_TRAN_CAN_ARG_MOTOR_TORQUE_MIN;
    motion.inner.motor_torque_high = (GREEN_TRAN_CAN_ARG_MOTOR_TORQUE_MIN >> 8) & 0xff;
    assert(motion.inner.motor_torque_low == (motion.out[2]));
    assert(motion.inner.motor_torque_high == (motion.out[3]));
    memset(&motion.inner, 0, sizeof(green_tran_ctrl_t));

    motion.inner.ipu_current_low = GREEN_TRAN_CAN_ARG_IPU_CURRENT_MIN;
    motion.inner.ipu_current_high = (GREEN_TRAN_CAN_ARG_IPU_CURRENT_MIN >> 8) & 0xff;
    assert(motion.inner.ipu_current_low == (motion.out[4]));
    assert(motion.inner.ipu_current_high == (motion.out[5]));
    memset(&motion.inner, 0, sizeof(green_tran_ctrl_t));

    motion.inner.fail_grade = GREEN_TRAN_CAN_ARG_FAIL_GRADE_EMERGENCY;
    assert(motion.inner.fail_grade == (motion.out[6] & 0b1111));
    memset(&motion.inner, 0, sizeof(green_tran_ctrl_t));

    motion.inner.work_mode = GREEN_TRAN_CAN_ARG_WORK_MODE_SPEED;
    assert(motion.inner.work_mode == ((motion.out[6] >> 4) & 0b1111));
    memset(&motion.inner, 0, sizeof(green_tran_ctrl_t));
}

void green_tran_test_dev()
{
    green_tran_dev_t dev = {0};
    dev.inner.motor_temperature = GREEN_TRAN_CAN_ARG_MOTOR_TEMPERATURE_MAX;
    assert(dev.inner.motor_temperature == dev.out[0]);
    memset(&dev.inner, 0, sizeof(green_tran_dev_t));

    dev.inner.ipu_temperature = GREEN_TRAN_CAN_ARG_IPU_TEMPERATURE_MAX;
    assert(dev.inner.ipu_temperature == dev.out[1]);
    memset(&dev.inner, 0, sizeof(green_tran_dev_t));

    dev.inner.ipu_voltage_low = (GREEN_TRAN_CAN_ARG_IPU_VOLTAGE_MAX & 0xff);
    dev.inner.ipu_voltage_high = ((GREEN_TRAN_CAN_ARG_IPU_VOLTAGE_MAX >> 8) & 0xff);
    assert(dev.inner.ipu_voltage_low == dev.out[2]);
    assert(dev.inner.ipu_voltage_high == dev.out[3]);
    memset(&dev.inner, 0, sizeof(green_tran_dev_t));

    dev.inner.torque_limit_drive_mode_low = (GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_DRIVE_MODE_MAX & 0xff);
    dev.inner.torque_limit_drive_mode_high = ((GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_DRIVE_MODE_MAX >> 8) & 0x0f);
    assert(dev.inner.torque_limit_drive_mode_low == dev.out[4]);
    assert(dev.inner.torque_limit_drive_mode_high == (dev.out[5] & 0x0f));
    memset(&dev.inner, 0, sizeof(green_tran_dev_t));

    dev.inner.torque_limit_generate_mode_low = (GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_GENERATE_MODE_MAX & 0x0f);
    dev.inner.torque_limit_generate_mode_high = ((GREEN_TRAN_CAN_ARG_TORQUE_LIMIT_GENERATE_MODE_MAX >> 4) && 0xff);
    assert(dev.inner.torque_limit_generate_mode_low == ((dev.out[5] >> 4) & 0x0f));
    assert(dev.inner.motor_temperature == dev.out[6]);
}

void green_tran_test_faile()
{
    green_tran_faile_t faile;
    faile.inner.code_low = GREEN_TRAN_CAN_ARG_DTC_CODE_MAX & 0xff;
    faile.inner.code_high = (GREEN_TRAN_CAN_ARG_DTC_CODE_MAX >> 8) & 0xff;
    assert(faile.inner.code_low == faile.out[1]);
    assert(faile.inner.code_high == faile.out[2]);
    memset(&faile.inner, 0, sizeof(green_tran_faile_t));

    faile.inner.cnt = GREEN_TRAN_CAN_ARG_DTC_CNT_MAX;
    assert(faile.inner.cnt == faile.out[3]);
    memset(&faile.inner, 0, sizeof(green_tran_faile_t));

    faile.inner.level = GREEN_TRAN_CAN_ARG_DTC_LEVEL_MAX;
    assert(faile.inner.level == faile.out[4]);
}
