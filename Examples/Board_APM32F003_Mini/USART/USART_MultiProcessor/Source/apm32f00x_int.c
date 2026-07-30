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

/** @addtogroup USART_MultiProcessor
  @{
*/

/** @defgroup USART_MultiProcessor_INT_Functions INT_Functions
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
    APM_DelayIsr();
}

/*!
 * @brief       This function handles USART1 receiver exception
 *
 * @param       None
 *
 * @retval      None
 */
void USART1_RX_IRQHandler(void)
{
    USART_SLAVE_RxIsr();
}

/*!
 * @brief       This function handles USART2 receiver exception
 *
 * @param       None
 *
 * @retval      None
 */
void USART2_RX_IRQHandler(void)
{
    USART_SLAVE_RxIsr();
}

/*!
 * @brief       This function handles USART3 receiver exception
 *
 * @param       None
 *
 * @retval      None
 */
void USART3_RX_IRQHandler(void)
{
    USART_SLAVE_RxIsr();
}
/**@} end of group USART_MultiProcessor_INT_Functions */
/**@} end of group USART_MultiProcessor */
/**@} end of group Examples */
