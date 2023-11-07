/*
 * S32K144开发板
 * 感谢原子哥的延时函数
*/

#include <clock.h>
#include <stdbool.h>
#include "sdk_project_config.h"

#include "errcode.h"
#include "util.h"
#include"uart.h"

void dev_online_update(Dev_Online *ins, uint32_t timeout)
{
	assert(ins != NULL);
    ins->tick_overflow = (ins->tick_cnt > OSIF_GetMilliseconds() + timeout) ? (1) : (0);
	ins->tick_cnt = OSIF_GetMilliseconds() + timeout;
}

// check online, device is online return true otherwise return false.
uint8_t dev_online_check(Dev_Online *ins, uint32_t timeout)
{
	assert(ins != NULL);
    if(ins->tick_overflow != 0) {
    	ins->online = (ins->tick_cnt + timeout >= OSIF_GetMilliseconds() + timeout) ? (true) : (false);
    } else {
    	ins->online = (ins->tick_cnt >= OSIF_GetMilliseconds()) ? (true) : (false);
    }
    return ins->online;
}
