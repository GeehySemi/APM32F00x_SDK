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
#include "apm32f00x_gpio.h"
#include "apm32f00x_misc.h"
#include "apm32f00x_eint.h"
#include "apm32f00x_usart.h"
#include "apm32f00x_rcm.h"

/** @addtogroup Examples
  @{
*/

/** @addtogroup USART_LIN
  @{
*/

/** @defgroup USART_LIN_Marcos Marcos
  @{
*/

/* Switch to master node or slave node */
#define Master

/**@} end of group USART_LIN_Marcos */

/** @defgroup USART_LIN_Structures Structures
  @{
*/

typedef struct
{
    uint8_t     ID;         /*!< Specifies the id */
    uint8_t     data[8];    /*!< Specifies the data */
    uint8_t     CheckSum;   /*!< Specifies the check sum */
} LIN_Message_T;

/**@} end of group USART_LIN_Structures */

/** @defgroup USART_LIN_Variables Variables
  @{
*/
#ifdef Master
LIN_Message_T MasterSend;
LIN_Message_T MasterReceived;

uint8_t MasterReceivedProces = 0;
uint8_t MasterReceiveDataProces = 0;
uint8_t MasterReceivedOverFlag = 0;
#else
LIN_Message_T SlaveReceived;

uint8_t SlaveReceivedProces = 0;
uint8_t SlaveReceivedDataProces = 0;
uint8_t SlaveReceivedOverFlag = 0;
#endif

/**@} end of group USART_LIN_Variables */

/** @defgroup USART_LIN_Functions Functions
  @{
*/

static void LIN_SendSyncSegment(USART_T* usart);
static uint8_t LIN_CheckPID(uint8_t id);
static void LIN_SendHead(USART_T* usart, LIN_Message_T data);
static uint8_t LIN_CheckSum(uint8_t id, uint8_t* data);
static void LIN_TxData(USART_T* usart, uint8_t* data);
static void LIN_SendAnswer(USART_T* usart, LIN_Message_T data);

/* LIN Init */
void LIN_Init(void);
#ifdef Master
void LIN_MasterSendSlave(void);
void LIN_MasterReadSlave(void);
#endif
/*!
 * @brief       Main program
 *
 * @param       None
 *
 * @retval      None
 *
 * @note
 */
int main(void)
{
    ConfigMasterClock();
    APM_MINI_LEDInit(LED2);
    APM_MINI_LEDOff(LED2);
    APM_DelayInit(APM_DELAY_MS);

    LIN_Init();
#ifdef Master
    LIN_MasterSendSlave();
    APM_Delay(500);
    LIN_MasterReadSlave();
#endif
    while(1)
    {

    }
}

/*!
 * @brief       LIN Init
 *
 * @param       None
 *
 * @retval      None
 */
void LIN_Init(void)
{
    USART_Config_T usartConfig;

    /*  BaudRate is 9600 */
    usartConfig.baudRate = 9600;
    /*  No interrupt */
    usartConfig.interrupt = USART_INT_NONE;
    /*  Enable transmitter and receiver */
    usartConfig.mode = USART_MODE_TX_RX;
    /*  Parity disable */
    usartConfig.parity = USART_PARITY_NONE;
    /*  One stop bit */
    usartConfig.stopBits = USART_STOP_BIT_1;
    /*  Word length is 8bit */
    usartConfig.wordLength = USART_WORD_LEN_8B;
    /*  USART1 configuration */
    USART_Config(USART1, &usartConfig);

    /*  Config LIN break detect length */
    USART_ConfigLINBreakDetectLength(USART1, USART_LBDL_10B);

    /*  Enable LIN mode */
    USART_EnableLIN(USART1);

    USART_EnableInterrupt(USART1, USART_INT_RX);

    NVIC_EnableIRQRequest(USART1_RX_IRQn, 0x01);

    USART_ClearStatusFlag(USART1, USART_FLAG_TXC);

    /*  Enable USART */
    USART_Enable(USART1);
}

#ifdef Master /* Master node */
/*!
 * @brief       Master received data flame process
 *
 * @param       None
 *
 * @retval      ERROR/SUCCESS: data verify is failed/successful.
 *
 */
uint8_t LIN_MasterReceivedProces(void)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        if (MasterSend.data[i] != MasterReceived.data[i])
        {
            return ERROR;
        }
    }

    if (LIN_CheckSum(MasterSend.ID, MasterSend.data) != MasterReceived.CheckSum)
    {
        return ERROR;
    }

    return SUCCESS;
}

void LIN_MasterSendSlave(void)
{
    MasterSend.ID = 0x23;

    /* The following data is the data sent from the master to the slave. */
    MasterSend.data[0] = 0x11;
    MasterSend.data[1] = 0x22;
    MasterSend.data[2] = 0x33;
    MasterSend.data[3] = 0x44;
    MasterSend.data[4] = 0x55;
    MasterSend.data[5] = 0x66;
    MasterSend.data[6] = 0x77;
    MasterSend.data[7] = 0x88;

    LIN_SendHead(USART1, MasterSend);
    LIN_SendAnswer(USART1, MasterSend);
}

void LIN_MasterReadSlave(void)
{
    MasterReceivedOverFlag = 0;
    MasterReceivedProces = 0;
    MasterReceiveDataProces = 0;

    MasterSend.ID = 0x33;

    /* Send the master header frame */
    LIN_SendHead(USART1, MasterSend);

    /* Wait for the slave to send data */
    while (MasterReceivedOverFlag == 0);

    if (LIN_MasterReceivedProces() == SUCCESS)
    {
        APM_MINI_LEDOn(LED2);
    }
}

/*!
 * @brief       Master interrupt server functions
 *
 * @param       None
 *
 * @retval      None
 *
 */
void LIN_ISR(void)
{
    uint8_t ReceiveData;

    if (USART_ReadIntFlag(USART1, USART_INT_FLAG_RX) == SET)
    {
        ReceiveData = USART_RxData8(USART1);

        MasterReceivedOverFlag = 0 ;

        if (MasterReceivedProces == 0)
        {
            if (MasterReceiveDataProces < 8)
            {
                MasterReceived.data[MasterReceiveDataProces] = ReceiveData ;
                MasterReceiveDataProces += 1 ;

                if (MasterReceiveDataProces == 8)
                {
                    MasterReceiveDataProces = 0 ;
                    MasterReceivedProces = 1 ;
                }
            }
        }
        else
        {
            MasterReceived.CheckSum = ReceiveData;
            MasterReceivedProces = 0 ;
            MasterReceivedOverFlag = 1 ;
        }
    }
}

#else /* Slave node */

/*!
 * @brief       Slave interrupt server functions
 *
 * @param       None
 *
 * @retval      None
 *
 */
void LIN_ISR(void)
{
    uint8_t ReceiveData;
    uint8_t ReceiveID;

    if (USART_ReadIntFlag(USART1, USART_INT_FLAG_RX) == SET)
    {
        ReceiveData = USART_RxData8(USART1);

        SlaveReceivedOverFlag = 0;

        if (SlaveReceivedProces == 0)       /*!< step1: sync */
        {
            /* Sync frame processing */
            if (ReceiveData == 0x55)
            {
                SlaveReceivedProces = 1 ;
            }
        }
        else if (SlaveReceivedProces == 1)  /*!< step2: id */
        {
            SlaveReceived.ID = ReceiveData ;
            ReceiveID = SlaveReceived.ID & 0x3f ;

            /* The master reads the slave data */
            if (ReceiveID == 0x33)
            {
                LIN_TxData(USART1, SlaveReceived.data);
                USART_TxData8(USART1, LIN_CheckSum(ReceiveID, SlaveReceived.data));

                /* wait for the data to be send */
                while (USART_ReadStatusFlag(USART1, USART_FLAG_TXBE) == RESET);
            }

            SlaveReceivedProces = 2 ;
        }
        else if (SlaveReceivedProces == 2) /*!< step3: data */
        {
            /* data frame processing */
            if (SlaveReceivedDataProces < 8)
            {
                SlaveReceived.data[SlaveReceivedDataProces] = ReceiveData ;
                SlaveReceivedDataProces += 1 ;

                if (SlaveReceivedDataProces == 8)
                {
                    SlaveReceivedDataProces = 0 ;
                    SlaveReceivedProces = 3 ;
                    return ;
                }
            }
        }
        else if (SlaveReceivedProces == 3) /*!< step4: checksum */
        {
            /* Check frame processing */
            SlaveReceived.CheckSum = ReceiveData ;
            SlaveReceivedProces = 0 ;
            SlaveReceivedOverFlag = 1 ;
        }
    }
}
#endif

static void LIN_SendSyncSegment(USART_T* usart)
{
    USART_TxData8(usart, 0x55);

    while (USART_ReadStatusFlag(usart, USART_FLAG_TXBE) == RESET);
}

static uint8_t LIN_CheckPID(uint8_t id)
{
    uint8_t returnpid ;
    uint8_t P0 ;
    uint8_t P1 ;

    P0 = (((id) ^ (id >> 1) ^ (id >> 2) ^ (id >> 4)) & 0x01) << 6 ;
    P1 = ((~((id >> 1) ^ (id >> 3) ^ (id >> 4) ^ (id >> 5))) & 0x01) << 7 ;

    returnpid = id | P0 | P1 ;

    return returnpid ;
}

static void LIN_SendHead(USART_T* usart, LIN_Message_T data)
{
    USART_TxBreak(usart);
    LIN_SendSyncSegment(usart);
    USART_TxData8(usart, LIN_CheckPID(data.ID));

    while (USART_ReadStatusFlag(usart, USART_FLAG_TXBE) == RESET);
}

static uint8_t LIN_CheckSum(uint8_t id, uint8_t* data)
{
    uint8_t i;
    uint16_t sum = 0;

    for (i = 0; i < 8; i++)
    {
        sum += data[i];

        if (sum & 0xff00)
        {
            sum &= 0x00ff;
            sum += 1;
        }
    }

    /* In the case of diagnostic frames, the classic checksum is used. */
    if (id != 0x3C)
    {
        sum += LIN_CheckPID(id);

        if (sum & 0xff00)
        {
            sum &= 0x00ff;
            sum += 1;
        }
    }

    sum = ~sum;
    return (uint8_t)sum ;
}

static void LIN_TxData(USART_T* usart, uint8_t* data)
{
    uint8_t t, txdata;

    for (t = 0; t < 8; t++)
    {
        txdata = data[t];

        USART_TxData8(usart, txdata);

        /* wait for the data to be send */
        while (USART_ReadStatusFlag(usart, USART_FLAG_TXBE) == RESET);
    }
}

static void LIN_SendAnswer(USART_T* usart, LIN_Message_T data)
{
    LIN_TxData(usart, data.data);
    USART_TxData8(usart, LIN_CheckSum(data.ID, data.data));

    /* wait for the data to be send */
    while (USART_ReadStatusFlag(usart, USART_FLAG_TXBE) == RESET);
}

/**@} end of group USART_LIN_Functions */
/**@} end of group USART_LIN */
/**@} end of group Examples */
