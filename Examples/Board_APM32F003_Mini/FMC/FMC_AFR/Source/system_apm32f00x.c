/**
 * @file        system_apm32f00x.c
 *
 * @brief       CMSIS Cortex-M0+ Device Peripheral Access Layer System Source File
 *
 * @version     V1.0.3
 *
 * @date        2026-04-30
 *
 * @attention
 *
 *  Copyright (C) 2023-2026 Geehy Semiconductor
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
#include "apm32f00x.h"

/** @addtogroup CMSIS
  @{
*/

/** @addtogroup APM32F00x_System
  * @brief APM32F00x system configuration
  @{
*/

/** @defgroup System_Macros
  @{
*/

#if !defined (LIRC_VALUE)
#define LIRC_VALUE   ((uint32_t)128000U)
#endif /* LIRC_VALUE */

#if !defined (HIRC_VALUE)
#define HIRC_VALUE   ((uint32_t)48000000U)
#endif /* HIRC_VALUE */


// #define MASTER_CLOCK_HXT    HXT_VALUE
// #define MASTER_CLOCK_LIRC   (128000U)
// #define MASTER_CLOCK_6MHz   (6000000U)
// #define MASTER_CLOCK_12MHz  (12000000U)
#define MASTER_CLOCK_24MHz  (24000000U)
// #define MASTER_CLOCK_48MHz  (48000000U)

/**@} end of group System_Macros */

/** @defgroup System_Variables
  @{
*/
#ifdef MASTER_CLOCK_HXT
    uint32_t SystemCoreClock = MASTER_CLOCK_HXT;
#elif defined MASTER_CLOCK_6MHz
    uint32_t SystemCoreClock = MASTER_CLOCK_6MHz;
#elif defined MASTER_CLOCK_12MHz
    uint32_t SystemCoreClock = MASTER_CLOCK_12MHz;
#elif defined MASTER_CLOCK_24MHz
    uint32_t SystemCoreClock = MASTER_CLOCK_24MHz;
#elif defined MASTER_CLOCK_48MHz
    uint32_t SystemCoreClock = MASTER_CLOCK_48MHz;
#elif defined MASTER_CLOCK_LIRC
    uint32_t SystemCoreClock = MASTER_CLOCK_LIRC;
#endif
/**@} end of group System_Variables */

/** @defgroup System_Functions
  @{
*/



#ifdef MASTER_CLOCK_HXT
    static void MasterClockHXT(void);
#elif defined MASTER_CLOCK_6MHz
    static void MasterClock6M(void);
#elif defined MASTER_CLOCK_12MHz
    static void MasterClock12M(void);
#elif defined MASTER_CLOCK_24MHz
    static void MasterClock24M(void);
#elif defined MASTER_CLOCK_48MHz
    static void MasterClock48M(void);
#elif defined MASTER_CLOCK_LIRC
    static void MasterClockLIRC(void);
#endif

/*!
 * @brief       Setup the microcontroller system.Initialize the Embedded Flash Interface and system clock
 *
 * @param       None
 *
 * @retval      None
 *
 * @note        This function should be used only after reset
 */
void SystemInit (void)
{
    uint8_t i;

    /* Disable global interrupt */
    __disable_irq();

    SysTick->CTRL = 0U;
    SysTick->LOAD = 0U;
    SysTick->VAL = 0U;

    for (i = 0U; i < 8U; i++)
    {
        NVIC->ICER[i] = 0xFFFFFFFFU;
        NVIC->ICPR[i] = 0xFFFFFFFFU;
    }

    /* Reset the RCM clock configuration to the default reset state */
    /* Set HIRC bit */
    RCM->ICC = 0X01;

    /* Reset ECC register */
    RCM->ECC = 0X00;

    /* Reset main clock to HIRC */
    RCM->MCC = 0xE1;

    /* Reset CSC register */
    RCM->CSC = 0x00;

    /* Reset CPUDIV, HIRCDIV and HDS */
    RCM->CLKDIV = 0x18;

    /* Reset all digital module */
    RCM->APBEN1 = 0XFF;
    RCM->APBEN2 = 0XFF;
    RCM->APBEN3 = 0XFF;

    /* Reset CSS register */
    RCM->CSS = 0x00;

    /* Reset COC register */
    RCM->COC = 0x00;
    while(RCM->COC_B.COEN == SET);
    RCM->COC = 0x00;

    /* Reset HIRCTRIM register */
    RCM->HIRCTRIM = 0x00;

    /* Enable global interrupt */
    __enable_irq();

    ConfigMasterClock();
}




/*!
 * @brief       Update SystemCoreClock variable according to Clock Register Values
 *              The SystemCoreClock variable contains the core clock (HCLK)
 *
 * @param       None
 *
 * @retval      None
 *
 * @note
 */
void SystemCoreClockUpdate(void)
{
    uint32_t sysClock, HIRCDIV;

    sysClock = RCM->MCS;

    switch (sysClock)
    {
        /* sys clock is HIRC */
        case 0xE1:
            HIRCDIV = ((RCM->CLKDIV_B.HDS == 0) ? 3 : 1);
            HIRCDIV <<= RCM->CLKDIV_B.HIRCDIV;
            SystemCoreClock = HIRC_VALUE / HIRCDIV;
            break;

        /* sys clock is LIRC */
        case 0xD2:
            SystemCoreClock = LIRC_VALUE;
            break;

        /* sys clock is HXT */
        case 0xB4:
            SystemCoreClock = HXT_VALUE;
            break;
        default:
            SystemCoreClock = LIRC_VALUE;
            break;
    }
}


/*!
 * @brief       Configures the master clock and cpu clock
 *
 * @param       None
 *
 * @retval      None
 */
void ConfigMasterClock (void)
{
#ifdef MASTER_CLOCK_HXT
    MasterClockHXT();
#elif defined MASTER_CLOCK_6MHz
    MasterClock6M();
#elif defined MASTER_CLOCK_12MHz
    MasterClock12M();
#elif defined MASTER_CLOCK_24MHz
    MasterClock24M();
#elif defined MASTER_CLOCK_48MHz
    MasterClock48M();
#elif defined MASTER_CLOCK_LIRC
    MasterClockLIRC();
#endif
 	SystemCoreClockUpdate();
}

#ifdef MASTER_CLOCK_HXT

/*!
 * @brief       Selects HXT as Master clock source and configure CPU clock frequency
 *
 * @param       None
 *
 * @retval      None
 */
static void MasterClockHXT(void)
{
    uint16_t counter = 0xFFFF;

    /* Enable Prefetch Buffer */
    FMC->CTRL1_B.PBEN = BIT_SET;
    /* Flash 0 wait state */
    FMC->CTRL1_B.LATENCY = 0;

    RCM->CLKDIV_B.CPUDIV = 0;
    RCM->CSC_B.CSIE = 0;
    RCM->MCC = 0xB4;

    while((RCM->CSC_B.CSIF == BIT_RESET) && (counter))
    {
        counter--;
    }

    if(RCM->CSC_B.CSIF == BIT_SET)
    {
        RCM->CSC_B.CSEN = BIT_SET;
        RCM->ICC_B.HIRCEN = BIT_RESET;
        RCM->CSS_B.CSSEN = BIT_SET;
    }
    else
    {
        RCM->CSC_B.CSBF = BIT_RESET;
    }
}


#elif defined MASTER_CLOCK_6MHz

/*!
 * @brief       Selects HIRC/8 as Master clock source and configure CPU clock
 *
 * @param       None
 *
 * @retval      None
 */
static void MasterClock6M(void)
{
    /* Enable Prefetch Buffer */
    FMC->CTRL1_B.PBEN = BIT_SET;
    /* Flash 0 wait state */
    FMC->CTRL1_B.LATENCY = 0;

    RCM->CLKDIV_B.CPUDIV = 0;
    RCM->CLKDIV_B.HDS = 1;
    RCM->CLKDIV_B.HIRCDIV = 3;
}

#elif defined MASTER_CLOCK_12MHz

/*!
 * @brief       Selects HIRC/4 as Master clock source and configure CPU clock
 *
 * @param       None
 *
 * @retval      None
 */
static void MasterClock12M(void)
{
    /* Enable Prefetch Buffer */
    FMC->CTRL1_B.PBEN = BIT_SET;
    /* Flash 0 wait state */
    FMC->CTRL1_B.LATENCY = 0;

    RCM->CLKDIV_B.CPUDIV = 0;
    RCM->CLKDIV_B.HDS = 1;
    RCM->CLKDIV_B.HIRCDIV = 2;
}

#elif defined MASTER_CLOCK_24MHz

/*!
 * @brief       Selects HIRC/2 as Master clock source and configure CPU clock
 *
 * @param       None
 *
 * @retval      None
 */
static void MasterClock24M(void)
{
    /* Enable Prefetch Buffer */
    FMC->CTRL1_B.PBEN = BIT_SET;
    /* Flash 0 wait state */
    FMC->CTRL1_B.LATENCY = 0;
    RCM->CLKDIV_B.HDS = 1;
    RCM->CLKDIV_B.CPUDIV = 0;
    RCM->CLKDIV_B.HIRCDIV = 1;
}

#elif defined MASTER_CLOCK_48MHz

/*!
 * @brief       Selects HIRC as Master clock source and configure CPU clock
 *
 * @param       None
 *
 * @retval      None
 */
static void MasterClock48M(void)
{
    /* Enable Prefetch Buffer */
    FMC->CTRL1_B.PBEN = BIT_SET;
    /* Flash 1 wait state */
    FMC->CTRL1_B.LATENCY = 1;

    RCM->CLKDIV_B.CPUDIV = 0;
    RCM->CLKDIV_B.HDS = 1;
    RCM->CLKDIV_B.HIRCDIV = 0;
}

#elif defined MASTER_CLOCK_LIRC

/*!
 * @brief       Selects LIRC as Master clock source and configure CPU clock
 *
 * @param       None
 *
 * @retval      None
 */
static void MasterClockLIRC(void)
{
    uint16_t counter = 0xFFFF;

    /* Enable Prefetch Buffer */
    FMC->CTRL1_B.PBEN = BIT_SET;
    /* Flash 0 wait state */
    FMC->CTRL1_B.LATENCY = 0;

    RCM->CLKDIV_B.CPUDIV = 0;
    RCM->CSC_B.CSIE = 0;
    RCM->MCS = 0xD2;

    while((RCM->CSC_B.CSIF == BIT_RESET) && (counter))
    {
        counter--;
    }

    if(RCM->CSC_B.CSIF == BIT_SET)
    {
        RCM->CSC_B.CSEN = BIT_SET;
        RCM->ICC_B.HIRCEN = BIT_RESET;
    }
    else
    {
        RCM->CSC_B.CSBF = BIT_RESET;
    }

}
#endif

/**@} end of group System_Functions */
/**@} end of group APM32F00x_System */
/**@} end of group CMSIS */
