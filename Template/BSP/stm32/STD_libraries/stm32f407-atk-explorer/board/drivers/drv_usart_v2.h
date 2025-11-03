#ifndef __DRV_USART_V2_H__
#define __DRV_USART_V2_H__

/*******************************************************************************
 * Include files
 ******************************************************************************/
#include "m_def.h"
#include "lowlevel_usart.h"
#ifdef __cplusplus
extern "C" {
#endif

#ifdef M_USING_USART_V2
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



/**
 * @}
 */




/*******************************************************************************
 * Global variable definitions ('extern')
 ******************************************************************************/




/*******************************************************************************
  Global function prototypes (definition in C source)
 ******************************************************************************/
int drv_usart_init(int index, uint32_t bound);
int drv_usart_poll_read(int index, uint8_t *buffer, int size);
int drv_usart_poll_write(int index, const uint8_t *buffer, int size);
#endif

#ifdef __cplusplus
}
#endif

#endif/* head */
/* ----------------------------- end of file -------------------------------- */
