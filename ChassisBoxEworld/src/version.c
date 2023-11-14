#include <log.h>
#include "status.h"
#include "stdint.h"
#include "errcode.h"
#include "version.h"

const char VERSION[] = VERSION_NUM;
const char VERSION_INFO[] = VERSION_INFO_STRING;
const AppInfo app_info = {
		.version = VERSION,
		.info = VERSION_INFO,
		.build_date = __DATE__,
		.build_time = __TIME__,
};

void print_version()
{
	const AppInfo const * info = &app_info;
	log_printf("**********************************************************\r\n");
	log_printf("*****************CHASSIS BOX POWER BY EWORLD**************\r\n");
	log_printf("version number: %s", info->version ,info->info);
	log_printf("version info: %s", info->info);
	log_printf("build date: %s %s\r\n", info->build_date, info->build_time);
	log_printf("**********************************************************\r\n");
}
