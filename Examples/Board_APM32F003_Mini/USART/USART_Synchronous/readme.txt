/*!
 * @file        readme.txt
 *
 * @brief       This file is routine instruction
 *
 * @version     V1.0.1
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

This example describes how to use USART peripheral Synchronous mode.
It will make a full duplex communication between the SPI and the UART1.
The SPI as the slave and the USART1 as the master.


&par Hardware Description

J2 and J3 Should be shorted.
using LED2(PB5).
using LED3(PB4).
UART1 TX(PD5)  -> SPI MOSI(PC6).
UART1 RX(PD6)  -> SPI MISO(PC7).
UART1 CLK(PD4) -> SPI SCK(PC5).


&par Directory contents

  - SPI/USART_Synchronous/Source/apm32f00x_int.c    Interrupt handlers
  - SPI/USART_Synchronous/Source/main.c             Main program


&par Hardware and Software environment

  - This example runs on APM32F003 MINI Devices.


&par IDE environment

MDK-ARM V5.36
EWARM V8.50.5.26295
Eclipse V2022-06（4.24.0）
