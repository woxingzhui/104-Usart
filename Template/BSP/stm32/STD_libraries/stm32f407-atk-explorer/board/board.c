/*******************************************************************************
 * Include files
 ******************************************************************************/
#include "board.h"

#include "bsp_led.h"
#include "bsp_usart.h"


#include <stdio.h>
#include "module_init.h"
#include "RRS_task.h"

/*******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/

/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/

/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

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

int InitTrigger()
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置系统中断优先级分组2
    uart_init(115200);/* 在调试组件中重复初始，这里是为了解决，串口调试卡死问题 */
    m_components_board_init();
#if defined(M_USING_OS_RRS)
    TaskScheduler_Init();
#endif

    return 0;
}

void JobTrigger()
{

    printf("os_start ...\r\n");
    m_components_init();

#if defined(M_USING_OS_RRS)
    TaskScheduler_Run();
#endif

#if defined(M_USING_OS_FREERTOS)
    vTaskStartScheduler();
#endif

    for (;;);
}

/**
 * @}
 */

/* ----------------------------- end of file -------------------------------- */
