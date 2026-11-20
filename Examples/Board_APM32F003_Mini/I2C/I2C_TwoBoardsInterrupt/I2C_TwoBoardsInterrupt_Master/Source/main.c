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

/** @addtogroup I2C_TwoBoardsInterrupt_Master
  @{
*/

/** @defgroup I2C_TwoBoardsInterrupt_Master_Macros Macros
  @{
*/

/* Master address  */
#define MASTER_ADDR         (0XA0)
/* Slave address  */
#define SLAVE_ADDR          (0XB0)

#define DATA_BUF_SIZE       (32)

/**@} end of group I2C_TwoBoardsInterrupt_Master_Macros */

/** @defgroup I2C_TwoBoardsInterrupt_Master_Variables Variables
  @{
*/

uint8_t dataBufPt = 0;
uint8_t readnum = 31;
uint8_t txDataBuf[DATA_BUF_SIZE] = {0};
uint8_t rxDataBuf[DATA_BUF_SIZE] = {0};

/* Direction. RX or TX  */
I2C_DIRECTION_T i2cDirection = I2C_DIRECTION_TX;

/**@} end of group I2C_TwoBoardsInterrupt_Master_Variables */

/** @defgroup I2C_TwoBoardsInterrupt_Master_Functions Functions
  @{
*/

/* I2C Init */
void I2C_Init(void);
/* Key process */
BOOL KeyPressed(void);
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
    ConfigMasterClock();
    APM_MINI_PBInit(BUTTON_KEY1, BUTTON_MODE_GPIO);
    APM_DelayInit(APM_DELAY_MS);
    I2C_Init();

    while(1)
    {
        if(KeyPressed())
        {
            /* Data buffer init  */
            DataBufInit();

            dataBufPt = 0;
            /* Send data to slave  */
            i2cDirection = I2C_DIRECTION_TX;
            /* Wait bus is idle  */
            while(I2C_ReadStatusFlag(I2C_FLAG_BUSBUSY) == SET);
            /* Generate a start condition */
            I2C_EnableGenerateStart();
            /* Wait end of transmission */
            while(dataBufPt < DATA_BUF_SIZE);

            APM_Delay(10);

            dataBufPt = 0;
            /* ACK when current byte being received  */
            I2C_ConfigAcknowledge(I2C_ACK_CURRENT);
            /* Receive data from slave  */
            i2cDirection = I2C_DIRECTION_RX;
            /* Wait bus is idle  */
            while(I2C_ReadStatusFlag(I2C_FLAG_BUSBUSY) == SET);
            /* Generate a start condition */
            I2C_EnableGenerateStart();
            /* Wait end of reception */
            while(dataBufPt < readnum);

            /* Verify data */
            if(!BufferCompare(txDataBuf, rxDataBuf, readnum))
            {
                while(1);
            }
        }
    }
}

/*!
 * @brief       I2C Init
 *
 * @param       None
 *
 * @retval      None
 */
void I2C_Init(void)
{
    GPIO_Config_T gpioConfig;
    I2C_Config_T i2cConfig;

    gpioConfig.pin = GPIO_PIN_4 | GPIO_PIN_5;
    gpioConfig.mode = GPIO_MODE_OUT_OD;
    gpioConfig.speed = GPIO_SPEED_2MHz;
    gpioConfig.intEn = GPIO_EINT_DISABLE;
    GPIO_Config(GPIOB, &gpioConfig);

    /* ACK when current byte being received  */
    i2cConfig.ack = I2C_ACK_CURRENT;
    /* Set Address  */
    i2cConfig.addr = SLAVE_ADDR;
    /* 7-bit address */
    i2cConfig.addrMode = I2C_ADDR_7_BIT;
    /* duty cycle = 2 */
    i2cConfig.dutyCycle = I2C_DUTYCYCLE_2;
    /* fMASTER is 24MHz */
    i2cConfig.inputClkFreqMhz = 24;
    /* Enable buffer and event interrupt */
    i2cConfig.interrupt = I2C_INT_BUFFER | I2C_INT_EVENT;
    /* Output clock frequency is 100KHZ */
    i2cConfig.outputClkFreqHz = 100000;
    I2C_Config(&i2cConfig);

    NVIC_EnableIRQRequest(IIC_IRQn, 0X01);

    /* Enable I2C */
    I2C_Enable();
}

/*!
 * @brief       I2C interrupt service routine
 *
 * @param       None
 *
 * @retval      None
 */
void I2C_Isr(void)
{
    /* Start condition generated */
    if(I2C_ReadStatusFlag(I2C_FLAG_START) == SET)
    {
        I2C_TxAddress7Bit(SLAVE_ADDR, i2cDirection);
    }

    /* Received address matched */
    if(I2C_ReadStatusFlag(I2C_FLAG_ADDR) == SET)
    {
        (void)I2C->STS3;
    }

    /* STS1_TXBEF = 1 and STS3_RWMF = 1 */
    if(I2C_ReadStatusFlag(I2C_FLAG_RWMF | I2C_FLAG_TXBE) == SET)
    {
        if(dataBufPt < DATA_BUF_SIZE)
        {
            I2C_TxData(txDataBuf[dataBufPt++]);
        }
        else
        {
            I2C_EnableGenerateStop();
        }
    }
    /* STS1_RXBNEF = 1 and STS3_RWMF = 0 */
    if((I2C_ReadStatusFlag(I2C_FLAG_RXBNE) == SET) && (I2C_ReadStatusFlag(I2C_FLAG_RWMF) == RESET))
    {
        if(dataBufPt < readnum)
        {
            if(dataBufPt == (readnum -2))
            {
                I2C_ConfigAcknowledge(I2C_ACK_NONE);
                I2C_EnableGenerateStop();
            }
            rxDataBuf[dataBufPt++] = I2C_RxData();
        }
    }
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
        txDataBuf[i] = 0xa0 + i;
        rxDataBuf[i] = 0;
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
 * @brief       Check Key is pressed
 *
 * @param       None
 *
 * @retval      Return TRUE if key has been pressed else return FALSE
 */
BOOL KeyPressed(void)
{
    BOOL ret = FALSE;

    if(APM_MINI_ReadPBState(BUTTON_KEY1) == BIT_RESET)
    {
        APM_Delay(50);
        if(APM_MINI_ReadPBState(BUTTON_KEY1) == BIT_RESET)
        {
            while(APM_MINI_ReadPBState(BUTTON_KEY1) == BIT_RESET);

            ret = TRUE;
        }
    }

    return ret;
}

/**@} end of group I2C_TwoBoardsInterrupt_Master_Functions */
/**@} end of group I2C_TwoBoardsInterrupt_Master */
/**@} end of group Examples */
