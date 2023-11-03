/*
 * 品智科技
 * S32K系列Printf输出函数
 */

//#include "FreeRTOS.h"
//#include "semphr.h"
#include "status.h"
#include "sdk_project_config.h"
#include "uart.h"


#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>


#include "uart.h"

static char USART1_TX_BUF[50];

//static SemaphoreHandle_t u1Semaphore;
//static BaseType_t u1_print_fault = pdFALSE;
//static BaseType_t u1_print_init_flag = pdFALSE;

Result_t u1_init()
{
	Result_t status;

//	u1Semaphore = xSemaphoreCreateBinary();
//	u1_print_init_flag = pdTRUE;

    /* Initialize LPUART instance
     *  -   See LPUART component for configuration details
     * If the initialization failed, trigger an hardware breakpoint
     */
//	INT_SYS_SetPriority(LPUART1_RxTx_IRQn,configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY);
    status = LPUART_DRV_Init(INST_LPUART_1, &lpUartState0, &lpuart_0_InitConfig0);
    return (status == STATUS_SUCCESS) ? SUCCESS : UART_INIT_FAILED_CODE;

}
//#include <stdio.h>
//#include "ewl_misra_types.h"
//#include "file_struc.h"
//int_t __write_console(__file_handle handle, uchar_t * buffer, size_t * count)
//{
//    uint32_t bytesRemain;
//    size_t bytes=*count;
//    uchar_t ret_car[]={"\r"};
//    LPUART_DRV_SendData(INST_LPUART_1, buffer, bytes);
//    while(LPUART_DRV_GetTransmitStatus(INST_LPUART_1, &bytesRemain) != STATUS_SUCCESS);
//    LPUART_DRV_SendData(INST_LPUART_1, ret_car, 1);
//    while(LPUART_DRV_GetTransmitStatus(INST_LPUART_1, &bytesRemain) != STATUS_SUCCESS);
//    return 0;
//}
//————————————————
//版权声明：本文为CSDN博主「weifengdq」的原创文章，遵循CC 4.0 BY-SA版权协议，转载请附上原文出处链接及本声明。
//原文链接：https://blog.csdn.net/weifengdq/article/details/102709053
void u1_printf(char *fmt,...)
{
	status_t status;
	va_list ap;
	va_start(ap,fmt);

	vsprintf((char*)USART1_TX_BUF,fmt,ap);
//	while(status != STATUS_SUCCESS) {
//		status = LPUART_DRV_GetTransmitStatus(INST_LPUART_1, NULL);
//	}
	status = LPUART_DRV_SendData(INST_LPUART_1, (uint8_t *)USART1_TX_BUF, strlen(USART1_TX_BUF)); //发送
	va_end(ap);
	while(status != STATUS_SUCCESS) {
//		taskYIELD(); // TODO: 已经进临界区了还需要调度吗?
//		status = LPUART_DRV_SendDataPolling(INST_LPUART_1, (uint8_t *)USART1_TX_BUF, strlen(USART1_TX_BUF)); //发送
		status = LPUART_DRV_GetTransmitStatus(INST_LPUART_1, NULL);
	}

}
//void u1_printf_in_task(char* fmt,...)
//{
//	DEV_ASSERT(u1_print_init_flag == pdTRUE);
//
//
//
//	if( xSemaphoreTake( u1Semaphore, ( TickType_t ) 100 ) != pdTRUE ) {
//		u1_print_fault = 2;
//		return;
//	}
//
//	u1_printf(fmt);
//	xSemaphoreGive( u1Semaphore );
//
//
//}
void PrintFloat(float value)
{
   int tmp,tmp1,tmp2,tmp3,tmp4,tmp5,tmp6;
   tmp = (int)value;
   tmp1=abs((int)((value-tmp)*10)%10);
   tmp2=abs((int)((value-tmp)*100)%10);
   tmp3=abs((int)((value-tmp)*1000)%10);
   tmp4=abs((int)((value-tmp)*10000)%10);
   tmp5=abs((int)((value-tmp)*100000)%10);
   tmp6=abs((int)((value-tmp)*1000000)%10);
   u1_printf("%d.%d%d%d%d%d%d",tmp,tmp1,tmp2,tmp3,tmp4,tmp5,tmp6);
}
//直接计算法计算crc
unsigned short do_crc(unsigned char *ptr, int len)
{
    unsigned int i;
    unsigned short crc = 0xFFFF;

    while(len--)
    {
        crc ^= *ptr++;
        for (i = 0; i < 8; ++i)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xA001;
            else
                crc = (crc >> 1);
        }
    }

    return crc;
}

