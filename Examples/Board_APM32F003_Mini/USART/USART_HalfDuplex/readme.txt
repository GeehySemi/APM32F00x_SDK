/*!
 * @file        readme.txt
 *
 * @brief       This file is routine instruction
 *
 * @version     V1.0.3
 *
 * @date        2025-05-31
 *
 * @attention
 *
 *  Copyright (C) 2023-2025 Geehy Semiconductor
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


&par Example Description

This example provides a basic communication between USART1 and USART2 using halt-duplex polling.


&par Hardware Description

J2 and J3 Should be shorted.
using LED2(PB5).
using LED3(PB4).
USART1 TX(PD5) <---> USART2 TX(PD3)


&par Software Description

After Initialization, USART2 will send some data to USART1 using halt-duplex polling.
if USART1 received data equal to USART2 sent data, LED2 will on,
else LED2 and LED3 will twinkle.


&par Directory contents

  - USART/USART_HalfDuplex/Source/apm32f00x_int.c     Interrupt handlers
  - USART/USART_HalfDuplex/Source/main.c                   Main program


&par Hardware and Software environment

  - This example runs on APM32F003 MINI Devices.


&par IDE environment

MDK-ARM V5.36
EWARM V8.50.5.26295
Eclipse V2022-06（4.24.0）
