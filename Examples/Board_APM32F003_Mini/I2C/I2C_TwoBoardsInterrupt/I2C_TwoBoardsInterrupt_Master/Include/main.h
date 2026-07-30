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
#include "apm32f00x_i2c.h"

/** @addtogroup Examples
  @{
*/

/** @addtogroup I2C_TwoBoardsInterrupt_Master
  @{
*/

/** @defgroup I2C_TwoBoardsInterrupt_Master_Functions Functions
  @{
*/

/* I2C interrupt service routine  */
void I2C_Isr(void);

/**@} end of group I2C_TwoBoardsInterrupt_Master_Functions */
/**@} end of group I2C_TwoBoardsInterrupt_Master */
/**@} end of group Examples */

#endif /*__MAIN_H */
