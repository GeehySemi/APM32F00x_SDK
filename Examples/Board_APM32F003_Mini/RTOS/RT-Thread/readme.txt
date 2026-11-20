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

This example describes how to use RT-Thread create task.

LED Toggle Task: The LED2 and LED3 constantly flickered alternately.


&par Software Description

Please unzip the following dependencies in the directory where the package resides beforehand.
  - Middlewares/RealThread/rtthread-nano-master.zip    RT-Thread Software Components


&par Hardware Description

USART1 TX(PD5)
USART1 RX(PD6)


&par Directory contents

  - RTOS/RT-Thread/Source/apm32f00x_int.c       Interrupt handlers
  - RTOS/RT-Thread/Source/main.c                Main program
  - RTOS/RT-Thread/Source/rtthread_board.c      RT-Thread firmware functions
  - RTOS/RT-Thread/Include/rtconfig.h           RT-Thread config functions
  - RTOS/RT-Thread/Source/finsh_port.c          RT-Thread finsh port functions


&par Hardware and Software environment

  - This example runs on APM32F003 MINI Devices.


&par IDE environment

MDK-ARM V5.36
EWARM V8.50.5.26295
Eclipse V2022-06（4.24.0）
