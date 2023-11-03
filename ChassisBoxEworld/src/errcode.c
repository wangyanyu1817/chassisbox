/*
 * errcode.c
 *
 *  Created on: 2023Äê2ÔÂ10ÈÕ
 *      Author: wangyanyu
 */
#include "stdint.h"
#include "errcode.h"



uint8_t get_timer_unique_id()
{
	static uint8_t id = 0;
	return id++;
}
