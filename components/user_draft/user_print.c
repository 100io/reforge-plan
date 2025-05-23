/*------------------------------------------------------
                 用户传输数据的驱动函数
@brief functions:
.
.
.
.
@attention:
    USART串口传输数据，串口+DMA传输数据，USB虚拟串口,可搭配VOFA使用，需要在CubeMX中先串口配置，在.h文件中更改其他。
@auther:Cherno
--------------------------------------------------------*/
#include "user_print.h"
#include "main.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
//=====================================================================================================
static UART_HandleTypeDef *pUART_handle = UARTHANDLE;

/*-----------------base communication functions
--------------------------------------------------------
@brief:
*/
//

/*-----------------use printf functions
--------------------------------------------------------
@brief:
*/
//
int Debug_Printf(const char *format, ...)
{
    char tmp[128];

    va_list argptr;
    va_start(argptr, format);
    vsnprintf(tmp, sizeof(tmp), format, argptr);
    va_end(argptr);

    return HAL_UART_Transmit(pUART_handle, (const uint8_t *)tmp, strlen(tmp), HAL_MAX_DELAY);
}

// 基于DJI
int Debug_Printf_DMA(const char *fmt, ...)
{
#if USART_DMA_MODE == 1
    static uint8_t tx_buf[256] = {0};
    static va_list ap;
    static uint16_t len;
    va_start(ap, fmt);
    len = vsprintf((char *)tx_buf, fmt, ap);
    va_end(ap);

    return HAL_UART_Transmit_DMA(pUART_handle, tx_buf, len);
    // return HAL_UART_Transmit(pUART_handle, tx_buf, len, HAL_MAX_DELAY;
#endif
}

//
void Conversion_float(uint8_t *buf, float *data)
{
    uint8_t *p = buf;
    for (uint8_t i = 0; i < 5; i++)
    {
        memcpy(&data[i], p, 4);
        p += 4;
    }
}

//=====================================================================================================

/*-----------------use VOFA+ functions
--------------------------------------------------------
@brief:
*/
//
int Debug_VOFA_Print_DMA(const char *fmt, ...)
{
#if USART_DMA_MODE == 1
    static uint8_t tx_buf[256] = {0};
    static va_list ap;
    static uint16_t len;
    va_start(ap, fmt);
    len = vsnprintf((char *)tx_buf, sizeof(tx_buf), fmt, ap);
    va_end(ap);

    HAL_UART_Transmit_DMA(pUART_handle, tx_buf, len);

    // VOFA+帧尾
    unsigned char tail[4] = {0x00, 0x00, 0x80, 0x7F};
    return HAL_UART_Transmit_DMA(pUART_handle, tail, sizeof(tail));
#endif    
}

//
int Debug_VOFA_Print_USB(const char *fmt, ...)
{
    static uint8_t tx_buf[255] = {0};
    static va_list ap;
    static uint16_t len;
    va_start(ap, fmt);
    len = vsnprintf((char *)tx_buf, sizeof(tx_buf), fmt, ap);
    va_end(ap);

    CDC_Transmit_FS(tx_buf, len);

    //VOFA+帧尾
    unsigned char tail[4] = {0x00, 0x00, 0x80, 0x7F};
    return CDC_Transmit_FS(tail, sizeof(tail));
}

//
void VOFA_Print(int8_t *tx_buf, uint32_t len) 
{
    uint8_t tail[4] = {0x00, 0x00, 0x80, 0x7F};
    uint16_t total_len = len + sizeof(tail);
    uint8_t combined[total_len];
    memcpy(combined, tx_buf, len);
    memcpy(combined + len, tail, sizeof(tail));
    HAL_UART_Transmit(pUART_handle, combined, sizeof(combined),HAL_MAX_DELAY);
    HAL_UART_Transmit_DMA(&pUART_handle, combined,sizeof(combined));
}

//
void VOFA_Print_DMA(uint8_t *tx_buf, uint32_t len)
{
    uint8_t tail[4] = {0x00, 0x00, 0x80, 0x7F};
    uint16_t total_len = len + sizeof(tail);
    uint8_t combined[total_len];
    memcpy(combined, tx_buf, len);
    memcpy(combined + len, tail, sizeof(tail));
    HAL_UART_Transmit_DMA(pUART_handle, combined, sizeof(combined));
}

//
void VOFA_Print_CDC(uint8_t *tx_buf, uint32_t len)
{
    uint8_t tail[4] = {0x00, 0x00, 0x80, 0x7F};
    uint16_t total_len = len + sizeof(tail);
    uint8_t combined[total_len];
    memcpy(combined, tx_buf, len);
    memcpy(combined + len, tail, sizeof(tail));
    CDC_Transmit_FS(combined, sizeof(combined));
}

/*-----------------XXX API_c
--------------------------------------------------------
@brief:
*/
//


/*------------------------end-------------------------*/


// 00 17 00 20
// 00000000 00010111 00000000 00100000

// 00 00 80 7F
// 00000000 00000000 10000000 01111111