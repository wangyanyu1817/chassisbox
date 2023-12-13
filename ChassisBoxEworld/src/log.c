/*
 * 品智科技
 * S32K系列Printf输出函数
 */

//#include "FreeRTOS.h"
//#include "semphr.h"
#include <log.h>
#include <log.h>
#include "status.h"
#include "sdk_project_config.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>


static char LOG_TX_BUF[512];


#if (LOG_OUTPUT == LOG_OUTPUT_CAN)

#include "can-mailbox.h"
#define LOG_CAN_SIGLE_SEND_LENGTH (8U)
static uint8_t log_can_msg_data[8] = {0x0c, 0x01, 0x00, 0x00};
flexcan_data_info_t log_can_msg_data_info =
{
        .msg_id_type = FLEXCAN_MSG_ID_STD,
};
static uint32_t log_can_msg_id = LOG_CAN_MSG_ID;

#endif


Result_t u1_init()
{
	Result_t status;

//	u1_print_init_flag = pdTRUE;

    /* Initialize LPUART instance
     *  -   See LPUART component for configuration details
     * If the initialization failed, trigger an hardware breakpoint
     */
//	INT_SYS_SetPriority(LPUART1_RxTx_IRQn,configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY);
    status = LPUART_DRV_Init(INST_LPUART_1, &lpUartState0, &lpuart_0_InitConfig0);
    return (status == STATUS_SUCCESS) ? SUCCESS : UART_INIT_FAILED_CODE;

}

void can2_printf(char *fmt,...)
{
	uint32_t length;
	uint8_t *data = LOG_TX_BUF;
	uint32_t send_cnt;
	uint8_t send_length = LOG_CAN_SIGLE_SEND_LENGTH;
	uint8_t last_send_length;
	status_t status;
	va_list ap;

	va_start(ap,fmt);
	vsprintf((char*)LOG_TX_BUF,fmt,ap);
	length = strlen(LOG_TX_BUF);
	send_cnt = length / LOG_CAN_SIGLE_SEND_LENGTH;
	last_send_length = length % LOG_CAN_SIGLE_SEND_LENGTH;
	if(last_send_length != 0) {
		send_cnt++;
	}
	while(send_cnt != 0) {
		if(send_cnt == 1) {
			send_length = last_send_length;
		}
		log_can_msg_data_info.data_length = send_length;
	    FLEXCAN_DRV_ConfigTxMb(REMOTER_LOG_CAN_INS, LOG_CAN_TX_MAILBOX, &log_can_msg_data_info, log_can_msg_id);
	    status = FLEXCAN_DRV_SendBlocking(REMOTER_LOG_CAN_INS, LOG_CAN_TX_MAILBOX, &log_can_msg_data_info, log_can_msg_id, data, 10);

		data += send_length;
		send_cnt--;
	}
}
void u1_printf(char *fmt,...)
{
	status_t status;
	va_list ap;
	va_start(ap,fmt);

	vsprintf((char*)LOG_TX_BUF,fmt,ap);
	status = LPUART_DRV_SendData(INST_LPUART_1, (uint8_t *)LOG_TX_BUF, strlen(LOG_TX_BUF)); //发送
	va_end(ap);
	while(status != STATUS_SUCCESS) {
		status = LPUART_DRV_GetTransmitStatus(INST_LPUART_1, NULL);
	}

}

void log_print_float(float value)
{
   int tmp,tmp1,tmp2,tmp3,tmp4,tmp5,tmp6;
   tmp = (int)round(value);
   tmp1=abs((int)round((value-tmp)*10)%10);
   tmp2=abs((int)round((value-tmp)*100)%10);
   tmp3=abs((int)round((value-tmp)*1000)%10);
   tmp4=abs((int)round((value-tmp)*10000)%10);
   tmp5=abs((int)round((value-tmp)*100000)%10);
   tmp6=abs((int)round((value-tmp)*1000000)%10);


#if (LOG_OUTPUT == LOG_OUTPUT_UART)
   u1_printf("%d.%d%d%d%d%d%d",tmp,tmp1,tmp2,tmp3,tmp4,tmp5,tmp6);
#elif (LOG_OUTPUT == LOG_OUTPUT_CAN)

   can2_printf("%1d.%1d%1d%1d%1d%1d%1d",tmp,tmp1,tmp2,tmp3,tmp4,tmp5,tmp6);
#endif
//	uint32_t length;
//	uint8_t *data = LOG_TX_BUF;
//	uint32_t send_cnt;
//	uint8_t send_length = LOG_CAN_SIGLE_SEND_LENGTH;
//	uint8_t last_send_length;
//	status_t status;
//	snprintf((char*)LOG_TX_BUF,12,"%.2f",value);
//	length = strlen(LOG_TX_BUF);
//	send_cnt = length / LOG_CAN_SIGLE_SEND_LENGTH;
//	last_send_length = length % LOG_CAN_SIGLE_SEND_LENGTH;
//	if(last_send_length != 0) {
//		send_cnt++;
//	}
//	while(send_cnt != 0) {
//		if(send_cnt == 1) {
//			send_length = last_send_length;
//		}
//		log_can_msg_data_info.data_length = send_length;
//	    FLEXCAN_DRV_ConfigTxMb(REMOTER_LOG_CAN_INS, LOG_CAN_TX_MAILBOX, &log_can_msg_data_info, log_can_msg_id);
//	    status = FLEXCAN_DRV_SendBlocking(REMOTER_LOG_CAN_INS, LOG_CAN_TX_MAILBOX, &log_can_msg_data_info, log_can_msg_id, data, 10);
//
//		data += send_length;
//		send_cnt--;
//	}
}


