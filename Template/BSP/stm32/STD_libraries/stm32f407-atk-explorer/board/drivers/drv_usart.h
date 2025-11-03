#ifndef __DRV_USART_H__
#define __DRV_USART_H__

/*******************************************************************************
 * Include files
 ******************************************************************************/
#include "m_def.h"

#if defined(M_USING_USART_V1)
#include "drv_usart_v1.h"
#endif


#if defined(M_USING_USART_V2)
#include "drv_usart_v2.h"
#endif


#ifdef __cplusplus
extern "C" {
#endif

#ifdef M_USING_USART_MANAGE
/**
 * @brief  default configuration.  
 */ 



/*******************************************************************************
 * Global type definitions ('typedef')
 ******************************************************************************/




/*******************************************************************************
 * Global pre-processor symbols/macros ('#define')
 ******************************************************************************/



/**
 * @addtogroup 
 * @{
 */

#if defined(M_USING_USART_V1)
#define USART_INIT()  drv_usart_init(COM_INDEX_1,115200)
#define USART_READ(buffer,size)  drv_usart_poll_read(COM_INDEX_1,(uint8_t*)buffer,size)
#define USART_WRITE(buffer,size) drv_usart_poll_write(COM_INDEX_1,(const uint8_t*)buffer,size)

#endif


/**
 * @}
 */




/*******************************************************************************
 * Global variable definitions ('extern')
 ******************************************************************************/




/*******************************************************************************
  Global function prototypes (definition in C source)
 ******************************************************************************/




 #endif

#ifdef __cplusplus
}
#endif

#endif/* head */
/* ----------------------------- end of file -------------------------------- */
