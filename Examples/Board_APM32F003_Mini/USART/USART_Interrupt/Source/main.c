/*!
 * @file        main.c
 *
 * @brief       Main program body
 *
 * @version     V1.0.2
 *
 * @date        2023-03-31
 *
 * @attention
 *
 *  Copyright (C) 2023 Geehy Semiconductor
 *
 *  You may not use this file except in compliance with the
 *  GEEHY COPYRIGHT NOTICE (GEEHY SOFTWARE PACKAGE LICENSE).
 *
 *  The program is only for reference, which is distributed in the hope
 *  that it will be useful and instructional for customers to develop
 *  their software. Unless required by applicable law or agreed to in
 *  writing, the program is distributed on an "AS IS" BASIS, WITHOUT
 *  ANY WARRANTY OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the GEEHY SOFTWARE PACKAGE LICENSE for the governing permissions
 *  and limitations under the License.
 */

/* Includes */
#include "main.h"

/** @addtogroup Examples
  @{
*/

/** @addtogroup USART_Interrupt
  @{
*/

/** @defgroup USART_Interrupt_Macros Macros
  @{
*/

#define DATA_BUF_SIZE       (32)

/**@} end of group USART_Interrupt_Macros */

/** @defgroup USART_Interrupt_Variables Variables
  @{
*/

uint8_t txDataPt = 0;
uint8_t rxDataPt = 0;

uint8_t rxDataBufUSART1[DATA_BUF_SIZE] = {0};
uint8_t txDataBufUSART2[DATA_BUF_SIZE] = {0};

/**@} end of group USART_Interrupt_Variables */

/** @defgroup USART_Interrupt_Functions Functions
  @{
*/

/* USART Init */
void USART_Init(void);
/* Data buffer init */
void DataBufInit(void);
/* Compares two buffers */
BOOL BufferCompare(uint8_t *buf1, uint8_t *buf2, uint8_t size);

/*!
 * @brief       Main program
 *
 * @param       None
 *
 * @retval      None
 */
int main(void)
{
    BOOL state = TRUE;
    ConfigMasterClock();
    APM_MINI_LEDInit(LED2);
    APM_MINI_LEDInit(LED3);
    APM_MINI_LEDOff(LED2);
    APM_MINI_LEDOff(LED3);
    APM_DelayInit(APM_DELAY_MS);

    DataBufInit();

    USART_Init();


    /* Wait until end of transmission */
    while(txDataPt < DATA_BUF_SIZE);
    /* Wait until end of reception */
    while(rxDataPt < DATA_BUF_SIZE);

    /* Verify data */
    state = BufferCompare(rxDataBufUSART1, txDataBufUSART2, DATA_BUF_SIZE);

    while(1)
    {
        /* Data is ok then turn off LED2 */
        if(state == TRUE)
        {
            APM_MINI_LEDOn(LED2);
        }
        else
        {
            APM_MINI_LEDToggle(LED2);
            APM_MINI_LEDToggle(LED3);
            APM_Delay(500);
        }
    }
}

/*!
 * @brief       USART Init
 *
 * @param       None
 *
 * @retval      None
 */
void USART_Init(void)
{
    USART_Config_T usartConfig;

    /*  BaudRate is 9600 */
    usartConfig.baudRate = 9600;
    /*  Receiver interrupt */
    usartConfig.interrupt = USART_INT_RX;
    /*  Enable receiver */
    usartConfig.mode = USART_MODE_RX;
    /*  Parity disable */
    usartConfig.parity = USART_PARITY_NONE;
    /*  One stop bit */
    usartConfig.stopBits = USART_STOP_BIT_1;
    /*  Word length is 8bit */
    usartConfig.wordLength = USART_WORD_LEN_8B;
    /*  USART1 configuration */
    USART_Config(USART1, &usartConfig);

    /*  Transmitter interrupt */
    usartConfig.interrupt = USART_INT_TX;
    /*  Enable transmitter */
    usartConfig.mode = USART_MODE_TX;
    /*  USART2 configuration */
    USART_Config(USART2, &usartConfig);

    /*  Enable USART1 */
    USART_Enable(USART1);
    /*  Enable USART2 */
    USART_Enable(USART2);

    /*  Enable USART1 Receiver IRQ request */
    NVIC_EnableIRQRequest(USART1_RX_IRQn, 0x02);
    /*  Enable USART2 transmitter IRQ request */
    NVIC_EnableIRQRequest(USART2_TX_IRQn, 0x01);
}

/*!
 * @brief       Data buffer init
 *
 * @param       None
 *
 * @retval      None
 */
void DataBufInit(void)
{
    uint8_t i;

    for(i = 0; i < DATA_BUF_SIZE; i++)
    {
        txDataBufUSART2[i] = 0xa0 + i;
        rxDataBufUSART1[i] = 0;
    }
}

/*!
 * @brief       Compares two buffers
 *
 * @param       buf1:    First buffer to be compared
 *
 * @param       buf1:    Second buffer to be compared
 *
 * @param       size:    Buffer size
 *
 * @retval      Return TRUE if buf1 = buf2 else return FALSE
 */
BOOL BufferCompare(uint8_t *buf1, uint8_t *buf2, uint8_t size)
{
    uint8_t i;

    for(i = 0; i < size; i++)
    {
        if(buf1[i] != buf2[i])
        {
            return FALSE;
        }
    }

    return TRUE;
}

/*!
 * @brief       USART1 receiver interrupt service routine
 *
 * @param       None
 *
 * @retval      None
 */
void USART1_RxIsr(void)
{
    if(USART_ReadIntFlag(USART1, USART_INT_FLAG_RX) == SET)
    {
        if(rxDataPt < DATA_BUF_SIZE)
        {
            rxDataBufUSART1[rxDataPt++] = USART_RxData8(USART1);
        }
        else
        {
            /* Disable USART1 receiver interrupt */
            USART_DisableInterrupt(USART1, USART_INT_RX);
        }
    }
}

/*!
 * @brief       USART2 transmitter interrupt service routine
 *
 * @param       None
 *
 * @retval      None
 */
void USART2_TxIsr(void)
{
    if(USART_ReadIntFlag(USART2, USART_INT_FLAG_TX) == SET)
    {
        if(txDataPt < DATA_BUF_SIZE)
        {
            USART_TxData8(USART2, txDataBufUSART2[txDataPt++]);
        }
        else
        {
            /* Disable USART2 transmitter interrupt */
            USART_DisableInterrupt(USART2, USART_INT_TX);
        }
    }
}

/**@} end of group USART_Interrupt_Functions */
/**@} end of group USART_Interrupt */
/**@} end of group Examples */
