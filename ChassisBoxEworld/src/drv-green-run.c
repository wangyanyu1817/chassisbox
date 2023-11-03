/*
 * drv-green-run.c
 *
 *  Created on: 2023Äê10ÔÂ18ÈÕ
 *      Author: wangyanyu
 */

 #include "errcode.h"
 #include "util.h"
#include "drv-green-run.h"

//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <memory.h>
//#include "../include/drv-green-run.h"

#if 0
/*******************************************************************************
* ???? :PriStruct
* ??            :???????????????
* ???? :in_s - ????
*           struct_pub_conf - ??????????? ???
* ???? : ?????????????????
* ???      : ?
* ???? :
*                         
* 2015/11/18, lei.l create this function
*******************************************************************************/
void PriStruct(char *in_s, const STRUCT_PUB_CONF *struct_pub_conf)
{
	int	i = 0, index = 0, field_len = 0;
	int	calloc_flag = 0;
	char	*pin_s = NULL;
	char	field_value[PRI_FIELD_DEL_LEN] = {0};
	char	*pfield_value = NULL;
	char	*pshow = NULL;
	FIELD_PRO	*pfield_pro = NULL;
 
	if (in_s == NULL || struct_pub_conf == NULL)
	{
		printf("PriStruct inparam error?\n");
		return ;
	}
 
	pin_s = in_s;
 
	//???????
	for (i = 0; i < struct_pub_conf->field_num; i++)
	{
		calloc_flag = 0;
 
		pfield_pro = (FIELD_PRO *)&struct_pub_conf->field_pro[i];
 
		//??????????buff?????????????
        /*PRI_WIDHT_DEL * 3  ???????"() [] =" ???*/
        if ((pfield_pro->field_len + PRI_WIDHT_DEL*3) >= PRI_FIELD_DEL_LEN)
		{
			pfield_value = (char *)calloc(pfield_pro->field_len + PRI_WIDHT_DEL*3, 1);
			if (pfield_value == NULL)
			{
				printf("PriStruct calloc error!\n");
				return ;
			}
			calloc_flag = 1;
		}
		else{ //???????PRI_FIELD_DEL_LEN 256 ????????????
			memset(field_value, 0, sizeof(field_value));
			pfield_value = field_value;
		}
 
		memset(pfield_value, ' ', PRI_WIDHT_DEL);
		//???????
		memcpy(pfield_value, pfield_pro->field_name, strlen(pfield_pro->field_name));
 
		field_len = pfield_pro->field_len;
		index = strlen(pfield_value);
 
		pshow = showPrintf(pin_s, field_len);
		if (pshow == NULL)
		{
			printf("PriStruct calloc error!");
			if (1 == calloc_flag)
			{
				free(pfield_value);
				pfield_value = NULL;
			}
			return;
		}
		sprintf(&pfield_value[index], "=[%s](%d)\n", pshow, strlen(pshow));
 
		printf(pfield_value);
 
		//?????????
		pin_s += field_len;
 
		if ( 1 == calloc_flag )
		{
			free(pfield_value);
			pfield_value = NULL;
		}
 
	}
 
	return ;
}
#endif
void print_motion(green_run_motion_t *motor)
{
    printf("\
    motor_torque = %d,\
    motor_speed = %d,\
    contactor = %d,\
    run = %d,\
    driver_mode = %d,\
    dir = %d,\
    state = %d,\
    fault_level = %d,\
    fault_dev_id = %d,\
    fault_code = %d,", 
    motor->inner.motor_torque_high << 8 && motor->inner.motor_torque_low,
    motor->inner.motor_speed_high << 8 && motor->inner.motor_speed_low,
    motor->inner.contactor,
    motor->inner.run,
    motor->inner.driver_mode,
    motor->inner.dir,
    motor->inner.state,
    motor->inner.fault_level,
    motor->inner.fault_dev_id,
    motor->inner.fault_code);
}
void print_dev(green_run_dev_t *motor)
{
    printf("\
    motor_voltage_high = %d, \n\
    motor_current_high = %d, \n\   
    motor_power = %d, \n\   
    motor_temperature = %d, \n\   
    ipu_temperature = %d, \n\   
    ctrl_mode = %d, \n\
    ",
    motor->inner.motor_voltage_high << 8 && motor->inner.motor_voltage_low,
    motor->inner.motor_current_high << 8 && motor->inner.motor_current_high,
    motor->inner.motor_power,
    motor->inner.motor_temperature,
    motor->inner.ipu_temperature,
    motor->inner.ctrl_mode
    );
}
void print_ctrl(green_run_ctrl_t *motor)
{
    printf("\
    work_state = %d, \n\
    work_mode = %d, \n\
    dir = %d, \n\
    control_mode = %d, \n\
    hand_brake = %d, \n\
    brake = %d, \n\
    acceleratur = %d, \n\
    gear = %d, \n\
    demand_torque_low = %d, \n\
    demand_torque_high = %d, \n\
    demand_speed_low = %d, \n\
    demand_speed_middle = %d, \n\
    demand_speed_high = %d, \n\
    reset = %d, \n\
    fase_power_down = %d, \n\
    ",
    motor->inner.work_state,
    motor->inner.work_mode,
    motor->inner.dir,
    motor->inner.control_mode,
    motor->inner.hand_brake,
    motor->inner.brake,
    motor->inner.acceleratur,
    motor->inner.gear,
    motor->inner.demand_torque_low,
    motor->inner.demand_torque_high,
    motor->inner.demand_speed_low,
    motor->inner.demand_speed_middle,
    motor->inner.demand_speed_high,
    motor->inner.reset,
    motor->inner.fase_power_down
    );
}
void test_green_motion_struct(green_run_motion_t *motor)
{
    for(int i = 0; i < GREEN_RUN_CAN_FRAME_LEN; i++) {
        // printf("%0xx", );

    }
}

//void main()
//{
//    green_run_motion_t motion;
//    green_run_dev_t dev;
//    green_run_ctrl_t ctrl;
//    print_motion(&motion);
//    print_dev(&dev);
//    print_ctrl(&ctrl);
//    // PriStruct((char *)&motion, &motion_struct);
//}
