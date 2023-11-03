/*
 * pin-in.c
 *
 *  Created on: 2023Äê10ÔÂ31ÈÕ
 *      Author: wangyanyu
 */

#include "sdk_project_config.h"

void test_pin_out_timer_callback()
{
	PINS_DRV_TogglePins(PTB, 1 << 8);
	PINS_DRV_TogglePins(PTA, 1 << 0);
	PINS_DRV_TogglePins(PTA, 1 << 14);
	PINS_DRV_TogglePins(PTA, 1 << 13);
	PINS_DRV_TogglePins(PTA, 1 << 12);
	PINS_DRV_TogglePins(PTA, 1 << 11);

	PINS_DRV_TogglePins(PTB, 1 << 9);
	PINS_DRV_TogglePins(PTB, 1 << 15);
	PINS_DRV_TogglePins(PTA, 1 << 1);
	PINS_DRV_TogglePins(PTB, 1 << 14);
	PINS_DRV_TogglePins(PTD, 1 << 3);
	PINS_DRV_TogglePins(PTB, 1 << 12);

	PINS_DRV_TogglePins(PTB, 1 << 13);
	PINS_DRV_TogglePins(PTA, 1 << 6);
	PINS_DRV_TogglePins(PTD, 1 << 4);
	PINS_DRV_TogglePins(PTA, 1 << 17);
	PINS_DRV_TogglePins(PTD, 1 << 2);
	PINS_DRV_TogglePins(PTB, 1 << 17);

	PINS_DRV_TogglePins(PTC, 1 << 8);
	PINS_DRV_TogglePins(PTB, 1 << 0);
	PINS_DRV_TogglePins(PTE, 1 << 7);
	PINS_DRV_TogglePins(PTC, 1 << 9);

	PINS_DRV_TogglePins(PTB, 1 << 16);
	PINS_DRV_TogglePins(PTA, 1 << 7);
	PINS_DRV_TogglePins(PTB, 1 << 2);
	PINS_DRV_TogglePins(PTB, 1 << 1);
	PINS_DRV_TogglePins(PTC, 1 << 14);
	PINS_DRV_TogglePins(PTB, 1 << 3);

	PINS_DRV_TogglePins(PTC, 1 << 15);
//	PINS_DRV_TogglePins(PTD, 1 << 10);
	PINS_DRV_TogglePins(PTA, 1 << 9);
	PINS_DRV_TogglePins(PTA, 1 << 8);
	PINS_DRV_TogglePins(PTA, 1 << 10);
	PINS_DRV_TogglePins(PTC, 1 << 5);
}

void test_pin_in_timer_callback()
{

}
