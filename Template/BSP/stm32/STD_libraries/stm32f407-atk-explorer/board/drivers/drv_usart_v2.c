/*******************************************************************************
 * Include files
 ******************************************************************************/
#include "drv_usart_v2.h"
#include "drv_delay.h"

#include "m_test_unity.h"



#ifdef M_USING_USART_V2
/*******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/



/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/
#define TX_BLOCK_TIMEOUT  20000




/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/
extern USART_TypeDef *COM_USART[COM_MAX];



/*******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/





/*******************************************************************************
 * Local variable definitions ('static')
 ******************************************************************************/





/*******************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/


/**
 * @addtogroup 
 * @{
 */
int _drv_usart_getc(int index,uint8_t* data)
{
    *data = -1;
    MEASURE_FUN_START(LOGIC_MEASURE_CHANNEL1);
    while (USART_GetFlagStatus(COM_USART[index], USART_FLAG_RXNE) == RESET);
    *data = COM_USART[index]->DR;
    MEASURE_FUN_END(LOGIC_MEASURE_CHANNEL1);
    return *data;   
}

int _drv_usart_putc(int index,uint8_t data)
{
    uint32_t block_timeout = TX_BLOCK_TIMEOUT;

    MEASURE_FUN_START(LOGIC_MEASURE_CHANNEL0);
    USART_ClearFlag(COM_USART[index], USART_FLAG_TC);
    COM_USART[index]->DR = data;
    while (USART_GetFlagStatus(COM_USART[index], USART_FLAG_TC) == RESET && --block_timeout);
    MEASURE_FUN_END(LOGIC_MEASURE_CHANNEL0);

    return (block_timeout != 0) ? 1 : -1;
}






int drv_usart_init(int index,uint32_t bound)
{
    lowlevel_usart_init(index,bound);
    
    return 0;
}

int drv_usart_poll_read(int index, uint8_t *buffer, int size)
{
    int cnt = 0;
    
    while (USART_GetFlagStatus(COM_USART[index], USART_FLAG_RXNE) == RESET);

    for(cnt = 0; cnt < size; cnt += sizeof(*buffer))
    {
        int ret = _drv_usart_getc(index,buffer);
        if(ret < 0)
        {
            return (cnt == 0) ? ret : cnt;
        }
        buffer++;
    }

    return cnt;
}



int drv_usart_poll_write(int index, const uint8_t *buffer, int size)
{
    int cnt = 0;

    for(cnt = 0; cnt < size; cnt += sizeof(*buffer))
    {
        int ret = _drv_usart_putc(index,*buffer);
        if(ret < 0)
        {
            return (cnt == 0) ? ret : cnt;
        }
        buffer++;
    }

    return cnt;
}

/**
 * @}
 */

#endif

/* ----------------------------- end of file -------------------------------- */
