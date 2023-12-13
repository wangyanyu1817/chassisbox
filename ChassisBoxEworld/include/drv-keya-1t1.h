/*
 * drv_keya_1t1.h
 *
 *  Created on: 2023年2月10日
 *      Author: wangyanyu
 */

#ifndef DRV_KEYA_1T1_H_
#define DRV_KEYA_1T1_H_

#define MOTOR_CNT 8U
#define MOTOR_DEV_TIMEOUT 200U
#define MOTOR_DEV_UPDATE_INTERVAL (100)
#define MOTOR_DEV_ADDR_CHECK_INTERVAL (1000)
#define MOTOR_DEV_SPEED_PRINT_INTERVAL (500)
#define MOTOR_MAX_SPEED 200
#define MAX_CAN_NODE (10)

//#define MOTOR_TIMER_PERIOD_MS ( 200 / portTICK_PERIOD_MS )

#define precharge_driver() \
	do { \
		PINS_DRV_SetPins(PTB, 1 << 8);\
		PINS_DRV_SetPins(PTA, 1 << 0);\
	}while(0)

#define unprecharge_driver() \
	do { \
		PINS_DRV_ClearPins(PTB, 1 << 8);\
		PINS_DRV_ClearPins(PTA, 1 << 0);\
	}while(0)

#define charge_driver() \
	do { \
		PINS_DRV_SetPins(PTA, 0xF << 11);\
	}while(0)

#define uncharge_driver() \
	do { \
		PINS_DRV_ClearPins(PTA, 0xF << 11);\
	}while(0)

//#define precharge_driver() PINS_DRV_SetPins(PTD, 1 << 16)
//#define unprecharge_driver() PINS_DRV_ClearPins(PTD, 1 << 16)
//#define charge_driver() PINS_DRV_SetPins(PTD, 1 << 15)
//#define uncharge_driver() PINS_DRV_ClearPins(PTD, 1 << 15)

#define keya_poweron() \
do {\
	precharge_driver();\
	OSIF_TimeDelay(5000);\
	charge_driver();\
	OSIF_TimeDelay(3000);\
	unprecharge_driver();\
} while(0)

#define keya_poweroff() \
do {\
	unprecharge_driver();\
	uncharge_driver();\
}while(0)

//#define KEYA_1T1_MOTOR_CAN_INS 			can1_ins
//#define KEYA_1T1_MOTOR_CAN_SUBSCRIBE 		can1_frame_subscribe
//#define KEYA_1T1_MOTOR_CAN_SEND_MAILBOX	TX_MAILBOX_CAN1
//#define KEYA_1T1_MOTOR_CAN_TIMEOUT 		1U



#define KEYA_1T1_MOTOR_PDOPERIOD_BASE 	0x600
#define KEYA_1T1_MOTOR_HEARTBEAT_CAN_BASE 0x700

#define KAYA_1T1_MOTOR_PERCHARGE_TIME (1000) //MS
#define KAYA_1T1_MOTOR_DISPERCHARGE_TIME (500) //MS

typedef enum {
	Installing,
	preCharge, // 预充电
	Charge, // 上电
	StartNet, // 启动can网络
	Enable, // 电机使能
	Operation, // 收发数据
	Disable, // 电机失能
	unCharge, // 电机断电
	Stop,
}KeYaDevState;

typedef enum {
	Online = 0,
	ArgEnable,
	Error,
	Vol,
	Tem,
	ArgSpeed,
	Current,
	Poi,
}KeYaGetArg;

typedef struct {
	int16_t speed; // 当前速度 TODO: 电流和速度是有符号数
	int16_t current;  // 当前电流
	int32_t poi; // 电机脉冲位置
}KeYaMove;

typedef struct {
	uint16_t error; // 错误码
	uint16_t error2; // 错误码2 没用到
	uint8_t enable; // 电机使能
	uint16_t vol; // 当前电压
	uint8_t tem; //
}KeYaDev;

typedef struct {
	KeYaMove move;
	KeYaDev dev;
	KeYaDevState state;
	Dev_Online online;
	uint8_t addr;
}KeYaState;

extern KeYaState MOTORKEYA[];

int keya_init();
void keya_reset();
void keya_start();
void keya_stop();
void keya_get_state(KeYaGetArg req, int32_t buf[], size_t len);
//int keya_send_speed_once(size_t i, Speed speed);
void keya_send_speed(int32_t speed[], uint8_t cnt);
void keya_get_speed(int32_t speed[], uint8_t cnt);
bool keya_is_online();
void keya_update();
void keya_motor_addr_check();
void keya_motor_speed_print();
static void keya_reset_one(size_t i);

static void keya_set_pdo_period(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len);
static void keya_net_node_start(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len);
static void keya_enable(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len);
static void keya_disable(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len);
static void keya_pdo_speed(Speed s, uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len);
static void keya_set_pdo_period(uint32_t dev_id, uint32_t* id, uint8_t data[], uint32_t *data_len);
#endif /* DRV_KEYA_1T1_H_ */
