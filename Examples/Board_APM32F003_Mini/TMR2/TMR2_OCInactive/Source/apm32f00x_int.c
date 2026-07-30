/*!
 * @file        apm32f00x_int.c
 *
 * @brief       Main Interrupt Service Routines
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
#include "apm32f00x_int.h"

/** @addtogroup Examples
  @{
*/

/** @addtogroup TMR2_OCInactive
  @{
*/

/** @defgroup TMR2_OCInactive_INT_Functions INT_Functions
  @{
*/

/*!
 * @brief       This function handles NMI exception
 *
 * @param       None
 *
 * @retval      None
 */
void NMI_Handler(void)
{
}

/*!
 * @brief       This function handles Hard Fault exception
 *
 * @param       None
 *
 * @retval      None
 */
void HardFault_Handler(void)
{

}

/*!
 * @brief       This function handles SVCall exception
 *
 * @param       None
 *
 * @retval      None
 */
void SVC_Handler(void)
{
}

/*!
 * @brief       This function handles PendSV_Handler exception
 *
 * @param       None
 *
 * @retval      None
 */
void PendSV_Handler(void)
{
}

/*!
 * @brief       This function handles SysTick exception
 *
 * @param       None
 *
 * @retval      None
 */
void SysTick_Handler(void)
{
}

/*!
 * @brief       This function handles TMR2_CC_IRQn exception
 *
 * @param       None
 *
 * @retval      None
 */
void TMR2_CC_IRQHandler(void)
{
    if(TMR2_ReadIntFlag(TMR2_INT_CH1CC) == SET)
    {
        TMR2_ClearIntFlag(TMR2_INT_CH1CC);
        GPIO_ClearBit(GPIOC, GPIO_PIN_4);
    }
    if(TMR2_ReadIntFlag(TMR2_INT_CH2CC) == SET)
    {
        TMR2_ClearIntFlag(TMR2_INT_CH2CC);
        GPIO_ClearBit(GPIOC, GPIO_PIN_5);
    }
    if(TMR2_ReadIntFlag(TMR2_INT_CH3CC) == SET)
    {
        TMR2_ClearIntFlag(TMR2_INT_CH3CC);
        GPIO_ClearBit(GPIOC, GPIO_PIN_6);
    }
}

/**@} end of group TMR2_OCInactive_INT_Functions */
/**@} end of group TMR2_OCInactive */
/**@} end of group Examples */
