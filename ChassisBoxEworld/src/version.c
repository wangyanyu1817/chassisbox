#include "status.h"
#include "stdint.h"
#include "errcode.h"
#include "version.h"
#include "uart.h"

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
	u1_printf("**********************************************************\r\n");
	u1_printf("*软件版本 %s 版本信息 %s\r\n",info->version ,info->info);
	u1_printf("*编译日期 %s 编译时间 %s", info->build_date, info->build_time);
	u1_printf("**********************************************************\r\n");
}
