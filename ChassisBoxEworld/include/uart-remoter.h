/*
 * can_REMOTER.h
 *
 *  Created on: 2023年3月14日
 *      Author: wangyanyu
 */

#ifndef CAN_REMOTER_H_
#define CAN_REMOTER_H_


#define REMOTER_CONFIG_ONLINE_TIMEOUT (500U)

#define REMOTER_UART_SEND_BLOCK_TIMEOUT  (2U)
#define REMOTER_UART_RECV_BLOCK_TIMEOUT  (30U)

#define UART_REMOTER_INS (INST_LPUART_1)

/*遥控器通信协议*/
#define REMOTER_MSG_RECV_MAX_LEN (10U)
#define REMOTER_MSG_SEND_MAX_LEN (9U)

#define REMOTER_RECV_BUTTON_HIGH (1U)
#define REMOTER_RECV_BUTTON_LOW (2U)
#define REMOTER_RECV_ROCKE_LEFT (3U)
#define REMOTER_RECV_ROCKE_RIGHT (4U)
#define REMOTER_RECV_ROCKE_SWITCH (5U)

#define REMOTER_SEND_STATE (1U)
#define REMOTER_SEND_SPEED (2U)
#define REMOTER_SEND_POWER (3U)
#define REMOTER_SEND_ESTOP (4U)


#define REMOTER_CAN_TX_INTER  (100U)
#define REMOTER_CAN_RX_INTER  (10U)

#define UART_REMOTER_RX_BUFFER_SIZE (30U)



#pragma pack(push, 1)
typedef union {
	uint8_t data[REMOTER_MSG_SEND_MAX_LEN];
	struct {
		uint8_t head1;
		uint8_t head2;
		uint8_t addr;
		uint8_t state;
		uint8_t speed;
		uint8_t power;
		uint8_t estop;
		uint8_t crc1;
		uint8_t crc2;
	}bit;
}RemoterControl;

//typedef union {
//	uint8_t data;
//	struct {
//		uint8_t unused:4;
//		uint8_t backup:1;
//		uint8_t D:1;
//		uint8_t C:1;
//		uint8_t mini_turn:1;
//		uint8_t B:1;
//		uint8_t A:1;
//		uint8_t estop:1;
//		uint8_t reset:1;
//		uint8_t spin:1;
//		uint8_t shift:1;
//		uint8_t straight:1;
//		uint8_t start:1;
//	}bit;
//}RemoterButton;

typedef union {
	uint8_t data[2]; // uinon 需要从data成员进行值操作，不能直接从union变量进行赋值, 变量的类型约束了位域最多多少位
	struct {
		uint8_t B:1; // 第一个字节最低位
		uint8_t A:1;
		uint8_t estop:1;
		uint8_t reset:1;
		uint8_t spin:1;
		uint8_t shift:1;
		uint8_t straight:1;
		uint8_t start:1; // 第一个字节最高位

		uint8_t unused:4; // 第二字节最低位
		uint8_t backup:1;
		uint8_t D:1;
		uint8_t C:1;
		uint8_t mini_turn:1; // 第二字节最高位
	}bit;
}RemoterButton;

typedef union {
	uint8_t data;
	struct {
		uint8_t speed:2;
		uint8_t mult_fun:3;
		uint8_t slant:3;
	}bit;
}RemoterSwitch; // 拨杆

typedef union {
	uint8_t data[REMOTER_MSG_RECV_MAX_LEN];
	struct {
		uint8_t head1;
		uint8_t head2;
		uint8_t addr;
		RemoterButton button;
		uint8_t rocke_left;
		uint8_t rocke_right;
		RemoterSwitch r_switch;
		uint8_t crc1;
		uint8_t crc2;
	}bit;
}RemoterState;
#pragma pack(pop)

int uart_remoter_init();
bool uart_remoter_is_online();
void uart_remoter_update();
//int uart_remoter_send_state();
void uart_remoter_rx_handle();
static void print_senddata(const uint8_t data[], size_t length);
static void print_recv_data(const uint8_t data[], size_t length);
static void test_union_mmap();
void uart_remoter_get_arg(uint8_t *speed, uint8_t *angle);
void uart_remoter_callback(void *driverState, uart_event_t event, void *userData);
#endif /* CAN_REMOTER_H_ */
