/*
 * version.h
 *
 *  Created on: 2023年4月21日
 *      Author: wangyanyu
 */

#ifndef VERSION_H_
#define VERSION_H_

//#define VERSION_NUM "V0.1.0.20230314_Base"
//#define VERSION_INFO_STRING "实现can接收模块，适配试验车编码器和电机驱动模块，上位机通信模块，实验车上，接收工控机的电机速度，发送给电机，向工控机发送编码器速度"
//
//#define VERSION_NUM "V0.2.0.20230314_Base"
//#define VERSION_INFO_STRING "试验车环境，发送编码器角度，接收电机速度，控制试验车完成"

//#define VERSION_NUM "V0.3.0.20230314_Base"
//#define VERSION_INFO_STRING "增加状态机和安全模块，监控车体状态, (2023年4月21日 不再支持状态机，复位按钮接芯片复位, 状态处理需要先完成控制算法，需要使用控制算法的接口，暂时停止)"

//#define VERSION_NUM "V0.3.0.20230421_Base\r\n"
//#define VERSION_INFO_STRING "flash 读写参数功能和通信接口, 软件参数持久化更改\r\n"

//#define VERSION_NUM "V0.4.0.20230726_Base\r\n"
//#define VERSION_INFO_STRING "运动算法模块实现\r\n"

//#define VERSION_NUM "V0.5.0.20231011_Base\r\n"
//#define VERSION_INFO_STRING "IED 3.5 移植,PCB硬件测试\r\n"

//#define VERSION_NUM "V0.6.0.Base\r\n"
//#define VERSION_INFO_STRING "can log debug, uart remoter test\r\n"

#define VERSION_NUM "V0.6.1.Base\r\n"
#define VERSION_INFO_STRING "encoder test. remoter test. motor test\r\n"

typedef struct {
	const char *version;
	const char *info;
	char build_date[32];
	char build_time[32];
}AppInfo;

void print_version();
#endif /* VERSION_H_ */
