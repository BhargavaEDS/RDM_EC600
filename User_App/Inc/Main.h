/**
  ******************************************************************************
  * @file    Project/STM32F0xx_StdPeriph_Templates/main.h 
  * @author  MCD Application Team
  * @version V1.5.0
  * @date    05-December-2014
  * @brief   Header for main.c module
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2014 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */
  
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

/* Includes ------------------------------------------------------------------*/

/*----- INCLUDE DEFAULT LIBRARIES --------------------------------------------*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>



/*----- INCLUDE PROGRAM HEADER FILES -----------------------------------------*/
#include "stm32f0xx.h"								// HARDWARE DEFINITION
#include "stm32f0xx_conf.h"							// CPU CONFIGURATION
#include "HW_Config.h"
#include "SPI_Flash.h"                                                          // EXTERNAL FLASH MEMORY VARIABLES & FUNCTIONS    
#include "SPI_MEMS.h"                                                           // MEMS SENSOR VARIABLES & FUNCTIONS
#include "VTS_Functions.h"                                                      // OTHER MISC FUNCTION RELATED TO DEVICE BEHAVIOUR
#include "App_RAM.h"								// RAM VARIABLE 
#include "GPRS.h"                                                               // GPRS VARIABLES & FUNCTIONS                                                              
#include "GNSS.h"                                                               // GNSS VARIABLES & FUNCTIONS
#include "TCP.h"                                                                // TCP Includes
#include "Configure_STM32.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

/****************************** ON/OFF CONTROL ********************************/
#define PWR_ENB                 PORT_DEVICE_ON->BSRR = PIN_DEVICE_ON             // EXTERNAL SUPPLY ON
#define PWR_DSB                 PORT_DEVICE_ON->BRR  = PIN_DEVICE_ON             // EXTERNAL SUPPLY OFF

#define CHRG_ON                 PORT_CHRG->BSRR  = PIN_CHRG                      // INTERNAL BATTERY CHARGING ON
#define CHRG_OFF                PORT_CHRG->BRR = PIN_CHRG                      // INTERNAL BNATTERY CHARGIONG OFF

#define WLED_ON                 PORT_STTS->BRR  = PIN_STTS
#define WLED_OFF                PORT_STTS->BSRR = PIN_STTS
#define WLED_TGL                PORT_STTS->ODR ^= PIN_STTS

#define NL_ON                   PORT_NL->BRR  = PIN_NL
#define NL_OFF                  PORT_NL->BSRR = PIN_NL
#define NL_TGL                  PORT_NL->ODR ^= PIN_NL

#define PPS_ON                  PORT_PPS->BRR  = PIN_PPS
#define PPS_OFF                 PORT_PPS->BSRR = PIN_PPS
    
#define PPS_TGL                 PORT_PPS->BSRR = PIN_PPS


    
#define PL_ON                   PORT_PL->BSRR = PIN_PL                          // PANIC LED ON
#define PL_OFF                  PORT_PL->BRR  = PIN_PL                          // PANIC LED OFF
#define PL_TGL                  PORT_PL->ODR ^= PIN_PL


#define OP1_STOP                PORT_DOUT1->BRR  = PIN_DOUT1                      // DISCONNECT GND THROUGH MOSFET
#define OP1_START               PORT_DOUT1->BSRR = PIN_DOUT1                      // PROVIDE GND THROUGH MOSFET


#define OP2_STOP                PORT_DOUT2->BRR  = PIN_DOUT2                      // DISCONNECT GND THROUGH MOSFET
#define OP2_START               PORT_DOUT2->BSRR = PIN_DOUT2                      // PROVIDE GND THROUGH MOSFET
#define OP2_TGL                 PORT_DOUT2->ODR ^= PIN_DOUT2 

//#define DOUT1_ON                PORT_DOUT1->BSRR = PIN_DOUT1;
//#define DOUT2_ON                PORT_DOUT2->BSRR = PIN_DOUT2;
//    
//#define DOUT1_OFF               PORT_DOUT1->BRR = PIN_DOUT1;
//#define DOUT2_OFF               PORT_DOUT2->BRR = PIN_DOUT2;
    
#define SYSTEM_SW_RESET        NVIC_SystemReset() //SCB->AIRCR = 0x05FA0000 | (unsigned long)0x04 

#define IS_AF(c)  ((c >= 'A') && (c <= 'F'))
#define IS_af(c)  ((c >= 'a') && (c <= 'f'))
#define IS_09(c)  ((c >= '0') && (c <= '9'))
#define ISVALIDHEX(c)  IS_AF(c) || IS_af(c) || IS_09(c)

#define CONVERTHEX_alpha(c)  (IS_AF(c) ? (c - 'A'+10) : (c - 'a'+10))
#define CONVERTHEX(c)   (IS_09(c) ? (c - '0') : CONVERTHEX_alpha(c))


extern uint8_t CAN_RxBuffer[9];
extern uint8_t CAN_RxLength;
extern uint32_t CAN_RxID;


void CAN_Send_Data(void);
#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
