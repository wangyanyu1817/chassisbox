/*
 * enc_oid.h
 *
 *  Created on: 2023年2月10日
 *      Author: wangyanyu
 */

#ifndef ENC_OID_H_
#define ENC_OID_H_


#define ENC_CNT 4UL
#define ENC_OID_DEV_TIMEOUT 500U
#define ENC_OID_PRINT_MS 500U
#define ENC_OID_CAN_TIMEOUT 100U

#define ENC_OID_CAN_CLEAR_FRMAE_LENGTH (4)

#define REDUCTION_RATIO (98. / 15.)  // 减速比

//#define ENC_OID_CAN_INS can0_ins
//#define ENC_OID_CAN_SUBSCRIBE can0_frame_subscribe
//#define ENC_OID_DEGREE_CAN_BASE 0x20
//#define ENC_OID_CAN_SEND_MAILBOX	TX_MAILBOX_CAN0

typedef struct {
	float degree;
	uint8_t addr;
	Dev_Online online;
}EncOID;

extern EncOID ENCOID[];
int enc_oid_init();
void enc_oid_start();
void enc_oid_get_degree(float buf[], size_t len);
void enc_oid_get_online(uint8_t buf[], size_t len);
bool  enc_oid_is_online();
void enc_oid_print();
static void check_enc();
#endif /* ENC_OID_H_ */
