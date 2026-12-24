/******************** (C) COPYRIGHT 2018 EDS-INDIA *****************************
* File Name     : Configure_STM32.h				 	       *
* Author        : DILEEP SINGH                                                 *
* Date          : 24/01/2018                                                   *
* Description   : This page contains all config function declaration           *
* Revision	: Rev0                                                         *
*******************************************************************************/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __Configure_CPU_H
#define __Configure_CPU_H

void INIT_SYSTEM(void);
void MCU_STNDBY(void);
void INIT_LSI(void);
void Enable_Alarm(void);
void INIT_USART_MAIN(void);
void SystemClock_Config(void);
void INIT_BKP(void);                                                            // RTC BACKUP REGISTER 
void INIT_RTC(void);                                                            // Initialize RTC
void INIT_GPIO(void);                                                           // GPIO FUNCTION
void INIT_ADC(void);                                                            // ADC FINCTION
void INIT_NVIC(void);                                                           // INTERRUPT CONTROL FUCNTION
void INIT_SysTick(void);                                                        // SYSTICK TIMER FUNCTION
void INIT_USART(void);                                                          // USART FUNCTION
void INIT_IWDG(void);                                                           // INDEPENDENT WATCH DOG FUNCTION
void INIT_EXTI(void);
void INIT_CAN(void);
void Error_Handler(void);

#define ADC1_DR_Address   0x40012440                                            // ADC 1 DATA REGISTER ADDRESS 

#define SLEEP_PRE_WAKE_OFFSET 0U
#define SLEEP_EXTRA_WAKE_TIME 0U
 
/*---------- VARIABLES -------------------------------------------------------*/
typedef void (*pFunction)(void);
static pFunction Jump_To_IAP;
static uint32_t JumpAddress;                                                           // JUMP ADDRESS TO JUST BETWEEN IAP OR MAIN PROGRAM
void Sleep_Peripheral_DeInit(void);
void DeInit_Section(void);


#endif