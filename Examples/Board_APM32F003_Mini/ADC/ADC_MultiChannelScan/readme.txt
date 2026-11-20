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

This example describes how to use ADC peripheral to scan multiple channels
input voltage in continuous scan mode with polling.


&par Hardware Description

J2 and J3 should be shorted.
using ADC_CHANNEL_0(PC5).
using ADC_CHANNEL_1(PC6).
using ADC_CHANNEL_2(PC4).
using USART1_TX(PD5).
using LED2(PB5).
using LED3(PB4).


&par Software Description

After Initialization, PC5/PC6/PC4 start to convert voltage.
The value of ADC channels will always be printed on USART1.


&par Directory contents

  - ADC/ADC_MultiChannelScan/Source/apm32f00x_int.c     Interrupt handlers
  - ADC/ADC_MultiChannelScan/Source/main.c              Main program


&par Hardware and Software environment

  - This example runs on APM32F003 MINI Devices.


&par IDE environment

MDK-ARM V5.36
EWARM V8.50.5.26295
Eclipse V2022-06（4.24.0）
