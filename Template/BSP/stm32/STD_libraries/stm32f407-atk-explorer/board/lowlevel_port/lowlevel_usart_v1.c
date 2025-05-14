/*******************************************************************************
 * Include files
 ******************************************************************************/
#include "lowlevel_usart_v1.h"

#if defined(M_USING_USART_LOWLEVEL_V1)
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
USART_TypeDef *COM_USART[COM_MAX] = {DEBUG_COM1};
GPIO_TypeDef *COM_TX_PORT[COM_MAX] = {DEBUG_COM1_TX_GPIO_PORT};
GPIO_TypeDef *COM_RX_PORT[COM_MAX] = {DEBUG_COM1_RX_GPIO_PORT};

const uint32_t COM_USART_CLK[COM_MAX] = {DEBUG_COM1_CLK};
const uint32_t COM_TX_PORT_CLK[COM_MAX] = {DEBUG_COM1_TX_GPIO_CLK};
const uint32_t COM_RX_PORT_CLK[COM_MAX] = {DEBUG_COM1_RX_GPIO_CLK};

const uint16_t COM_TX_PIN[COM_MAX] = {DEBUG_COM1_TX_PIN};
const uint16_t COM_RX_PIN[COM_MAX] = {DEBUG_COM1_RX_PIN};

const uint16_t COM_TX_PIN_SOURCE[COM_MAX] = {DEBUG_COM1_TX_SOURCE};
const uint16_t COM_RX_PIN_SOURCE[COM_MAX] = {DEBUG_COM1_RX_SOURCE};

const uint16_t COM_TX_AF[COM_MAX] = {DEBUG_COM1_TX_AF};
const uint16_t COM_RX_AF[COM_MAX] = {DEBUG_COM1_RX_AF};
/*******************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/

/**
 * @addtogroup
 * @{
 */
int lowlevel_usart_gpio_init(int index)
{

  GPIO_InitTypeDef GPIO_InitStructure;

  /* Enable GPIO clock */
  RCC_AHB1PeriphClockCmd(COM_TX_PORT_CLK[index] | COM_RX_PORT_CLK[index], ENABLE);

  /* Connect PXx to USARTx_Tx, USARTx_Rx */
  GPIO_PinAFConfig(COM_TX_PORT[index], COM_TX_PIN_SOURCE[index], COM_TX_AF[index]);
  GPIO_PinAFConfig(COM_RX_PORT[index], COM_RX_PIN_SOURCE[index], COM_RX_AF[index]);

  /* Configure USART Tx as alternate function  */
  GPIO_InitStructure.GPIO_Pin = COM_TX_PIN[index];
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
  GPIO_Init(COM_TX_PORT[index], &GPIO_InitStructure);

  /* Configure USART Rx as alternate function  */
  GPIO_InitStructure.GPIO_Pin = COM_RX_PIN[index];
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_Init(COM_RX_PORT[index], &GPIO_InitStructure);

  return 0;
}

int lowlevel_usart_init(int index, uint32_t bound)
{
  USART_InitTypeDef USART_InitStructure;
  lowlevel_usart_gpio_init(index);

  /* Enable UART clock */
  if (index == COM_INDEX_1)
  {
    /* Enable UART1 clock */
    RCC_APB2PeriphClockCmd(COM_USART_CLK[index], ENABLE);
  }
  else
  {
    /* Enable UART2,3 clock */
    RCC_APB1PeriphClockCmd(COM_USART_CLK[index], ENABLE);
  }

  USART_InitStructure.USART_BaudRate = bound;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_StopBits = USART_StopBits_1;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

  USART_Init(COM_USART[index], &USART_InitStructure);
  USART_Cmd(COM_USART[index], ENABLE);

  return 0;
}




/**
 * @}
 */
#endif
/* ----------------------------- end of file -------------------------------- */
