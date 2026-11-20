/*!
 * @file        main.c
 *
 * @brief       Main program body
 *
 * @version     V1.0.0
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

/** @addtogroup TMR2_OCInactive
  @{
*/

/** @defgroup TMR2_OCInactive_Functions Functions
  @{
*/

void FMC_OPT(void);
/* TMR2 Init */
void TMR2_Init(void);

/* GPIO Init */
void GPIO_Init(void);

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
    FMC_OPT();
    APM_MINI_LEDInit(LED2);
    APM_MINI_LEDInit(LED3);

    GPIO_Init();
    TMR2_Init();

    while(1)
    {
    }
}

/*!
 * @brief       TMR2 Init
 *
 * @param       None
 *
 * @retval      None
 */
void TMR2_Init(void)
{
    TMR2_OCConfig_T ocConfigStruct;

    /* Set counter = 1000, divider = 2^4 */
    TMR2_ConfigTimerBase(4, 1000);

    ocConfigStruct.channel = TMR2_CHANNEL_1;
    /* TMR2 CH1 delay = 400/1MHz = 400us */
    ocConfigStruct.count = 400;
    ocConfigStruct.mode = TMR2_OC_MODE_INACTIVE;
    ocConfigStruct.OCxOutputState = TMR2_OC_OUTPUT_ENABLE;
    ocConfigStruct.OCxPolarity = TMR2_OC_POLARITY_HIGH;
    TMR2_ConfigOutputCompare(&ocConfigStruct);

    ocConfigStruct.channel = TMR2_CHANNEL_2;
    /* TMR2 CH2 delay = 600/1MHz = 600us */
    ocConfigStruct.count = 600;
    TMR2_ConfigOutputCompare(&ocConfigStruct);

    ocConfigStruct.channel = TMR2_CHANNEL_3;
    /* TMR2 CH3 delay = 800/1MHz = 800us */
    ocConfigStruct.count = 800;
    TMR2_ConfigOutputCompare(&ocConfigStruct);

    TMR2_DisableAutoReloadBuffer();

    TMR2_EnableInterrupt(TMR2_INT_CH1CC | TMR2_INT_CH2CC | TMR2_INT_CH3CC);
    NVIC_EnableIRQRequest(TMR2_CC_IRQn, 0x01);

    /* Enable TMR2  */
    TMR2_Enable();
}

/*!
 * @brief       GPIO Init
 *
 * @param       None
 *
 * @retval      None
 */
void GPIO_Init(void)
{
    GPIO_Config_T gpio_struct;
    gpio_struct.mode = GPIO_MODE_OUT_PP;
    gpio_struct.pin = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6;
    gpio_struct.speed = GPIO_SPEED_10MHz;
    gpio_struct.intEn = GPIO_EINT_DISABLE;
    GPIO_Config(GPIOC, &gpio_struct);

    GPIO_SetBit(GPIOC, GPIO_PIN_4);
    GPIO_SetBit(GPIOC, GPIO_PIN_5);
    GPIO_SetBit(GPIOC, GPIO_PIN_6);
}

/*!
 * @brief       IO remapping
 *
 * @param       None
 *
 * @retval      None
 */
void FMC_OPT(void)
{
    if(!(OB->AFR & 0x01))
    {
        FMC_Unlock();
        FMC_EraseOptionByte();
        NVIC_SystemReset();
    }
}
/**@} end of group TMR2_OCInactive_Functions */
/**@} end of group TMR2_OCInactive */
/**@} end of group Examples */
