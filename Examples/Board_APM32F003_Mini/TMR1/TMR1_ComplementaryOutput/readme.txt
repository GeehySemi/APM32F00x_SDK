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

This example describes how to configure the TMR1 peripheral to generate
complementary TMR1 signals, to insert a defined dead time value.


&par Hardware Description

using LED2(PB5).
using LED3(PB4).
using TMR1_CH1(PC6).
using TMR1_CH1N(PC3).


&par Software Description

PC6 is set to TMR1_CH1, while PC3 is set to TMR1_CH1N.
The waveform can be show be displayed using an oscilloscope by conneceting to PC6 and PC3.


&par Directory contents

  - TMR1/TMR1_ComplementaryOutput/Source/apm32f00x_int.c    Interrupt handlers
  - TMR1/TMR1_ComplementaryOutput/Source/main.c             Main program


&par Hardware and Software environment

  - This example runs on APM32F003 MINI Devices.


&par IDE environment

MDK-ARM V5.36
EWARM V8.50.5.26295
Eclipse V2022-06（4.24.0）
