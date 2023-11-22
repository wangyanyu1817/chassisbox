/*
 * can-mailbox.h
 *
 *  Created on: 2023Äê10ÔÂ25ÈÕ
 *      Author: wangyanyu
 */

#ifndef INCLUDE_CAN_MAILBOX_H_
#define INCLUDE_CAN_MAILBOX_H_

// can0 have 32 mailboxs
// can1 have 16 mail boxs
// can2 have 16 mail boxs
// each device have unique rx mail box and tx mail box

#define CAN_MAILBOX_CNT (2U)

//void green_tran_callback(flexcan_msgbuff_t *msg);
//#define GREEN_TRAN_CAN_RX_CALLBACK (green_tran_callback)
//#define GREEN_TRAN_CAN_INS (INST_FLEXCAN_CONFIG_1)
//#define GREEN_TRAN_CAN_RX_LENGTH (8U)
//#define GREEN_TRAN_CAN_RX_TYPE (FLEXCAN_MSG_ID_EXT)
//#define GREEN_TRAN_CAN_RX_MAILBOX (0U)
//#define GREEN_TRAN_CAN_RX_MASK (~(0x18fff2ff))
////#define GREEN_TRAN_CAN_RX_MASK (~(0x18ff42f0 | 0x18ff52f0 | 0x18ff82f0 | 0x18fdd2f0 | 0xf))
//#define GREEN_TRAN_CAN_TX_MAILBOX (1U)

//
//void can_remoter_callback(flexcan_msgbuff_t *msg);
//#define CAN_REMOTER_CAN_RX_CALLBACK (can_remoter_callback)
//#define CAN_REMOTER_CAN_INS (INST_FLEXCAN_CONFIG_2)
//#define CAN_REMOTER_CAN_RX_LENGTH (6U)
//#define CAN_REMOTER_CAN_RX_TYPE (FLEXCAN_MSG_ID_STD)
//#define CAN_REMOTER_CAN_RX_MAILBOX (2U)
//#define CAN_REMOTER_CAN_RX_MASK (0x00)
//#define CAN_REMOTER_CAN_TX_MAILBOX (3U)

void encoder_oid_can_callback( flexcan_msgbuff_t *msg );
#define ENC_OID_CAN_RX_CALLBACK (encoder_oid_can_callback)
#define ENC_OID_CAN_INS (INST_FLEXCAN_CONFIG_2)
#define ENC_OID_CAN_RX_TYPE (FLEXCAN_MSG_ID_STD)
#define ENC_OID_CAN_RX_MASK (~(0x6ff))
// TODO: modify this
#define ENC_OID_CAN_RX_LENGTH (6U)
#define ENC_OID_CAN_RX_MAILBOX (4U)
#define ENC_OID_DEGREE_CAN_BASE 0x20
#define ENC_OID_CAN_SEND_MAILBOX	(5U)
#define ENC_OID_CAN_MSG_BUFF_ID (1) // one device have only one id. do not share id between different devices. ref line 14

void motor_keya_1t1_can_callback( flexcan_msgbuff_t *msg );
#define KEYA_1T1_MOTOR_CAN_RX_CALLBACK (motor_keya_1t1_can_callback)
#define KEYA_1T1_MOTOR_CAN_INS (INST_FLEXCAN_CONFIG_1)
#define KEYA_1T1_MOTOR_CAN_RX_TYPE (FLEXCAN_MSG_ID_STD)
#define KEYA_1T1_MOTOR_CAN_RX_LENGTH (8U)
#define KEYA_1T1_MOTOR_CAN_RX_MAILBOX (6U)
#define KEYA_1T1_MOTOR_CAN_SEND_MAILBOX	(7U)
#define KEYA_1T1_MOTOR_CAN_SEND_TIMEOUT (3)
#define KEYA_1T1_MOTOR_CAN_MSG_BUFF_ID (0) // one device have only one id. do not share id between different devices. ref line 14

#define KEYA_1T1_MOTOR_MOVE_CAN_BASE 		0x180
#define KEYA_1T1_MOTOR_ENABLE_CAN_BASE	0x200
#define KEYA_1T1_MOTOR_UNUSE_CAN_BASE 		0x280
#define KEYA_1T1_MOTOR_DEV_CAN_BASE 		0x380
#define KEYA_1T1_MOTOR_DEV_CAN_SDO_ACK_BASE 		0x580
//#define KEYA_1T1_MOTOR_CAN_RX_MASK (~(KEYA_1T1_MOTOR_MOVE_CAN_BASE | KEYA_1T1_MOTOR_ENABLE_CAN_BASE | KEYA_1T1_MOTOR_UNUSE_CAN_BASE | KEYA_1T1_MOTOR_DEV_CAN_BASE | KEYA_1T1_MOTOR_DEV_CAN_SDO_ACK_BASE | 0xF))
#define KEYA_1T1_MOTOR_CAN_RX_MASK (0)
//#define LOG_CAN_RX_MAILBOX (8U) // log just tx
#define LOG_CAN_TX_MAILBOX (9U)

extern flexcan_msgbuff_t CAN_MSG[];
extern flexcan_data_info_t CAN_RECV_MB_CONFIG[];


typedef struct {
	uint32_t type;
	uint32_t mb_id;
	uint32_t mask;

}can_mailbox_mask;



#endif /* INCLUDE_CAN_MAILBOX_H_ */
