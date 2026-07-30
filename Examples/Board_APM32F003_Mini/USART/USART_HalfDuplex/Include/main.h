/*!
 * @file        main.h
 *
 * @brief       Header for main.c module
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

/* Define to prevent recursive inclusion */
#ifndef __MAIN_H
#define __MAIN_H

/* Includes */
#include "Board.h"
#include "apm32f00x_gpio.h"
#include "apm32f00x_misc.h"
#include "apm32f00x_eint.h"
#include "apm32f00x_usart.h"
#include "apm32f00x_rcm.h"

/** @addtogroup Examples
  @{
*/

/** @addtogroup USART_HalfDuplex
  @{
*/

/** @defgroup USART_HalfDuplex_Macros Macros
  @{
*/

#define USART_BAUDRATE                  115200
#define USART1_TX_GPIO_PORT             GPIOD
#define USART1_TX_PIN                   GPIO_PIN_5

#define USART2_TX_GPIO_PORT             GPIOD
#define USART2_TX_PIN                   GPIO_PIN_3

/**@} end of group USART_HalfDuplex_Macros */
/**@} end of group USART_HalfDuplex */
/**@} end of group Examples */

#endif
