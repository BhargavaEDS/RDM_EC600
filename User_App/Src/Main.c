/******************** (C) COPYRIGHT 2018 EDS INDIA *****************************
* File Name     : Main.c					               *
* Author        : DILEEP SINGH                                                 *
* Date          : 24/01/2018                                                   *
* Description   : This is main file of Micro-controller     		       *
--------- Defination for Bkp Register -----------------------------------------*
* BKP_DR_0      : Main Server Backup Count "TCP_BackCnt[MAIN]"                 *
* BKP_DR_1      : Tertiary Frame Number && Flag_PowerOff                       *
* BKP_DR_2      : STOP MODE TIME                                               *
* BKP_DR_3      : FRAME NUMBER  && Flag_Emrgcy                                 *
* BKP_DR_4      : RTC TIME OR IAP Call                                         *
* REMARK        : THIS VERSION IS TO FOCUS ON AIS-140                          *

******************Revision History *********************************************
1. SW : V-1.0.0 : ICAT Testing & before finalising Protocol


*******************************************************************************/

#include "Main.h"
#include "App_Init.h"                                                           // STARTUP APP FUNCTIONS 

// main.c 530 ,line
// ACTV number extract by , changes

FlagStatus Flag_OB_APLY;
uint32_t FA;

extern void INIT_SYSTEM(void);
void CONFIG_OB(void);

#define APPLICATION_ADDRESS    (uint32_t)0x08005000 

#if   (defined ( __CC_ARM ))
__IO uint32_t VectorTable[48] __attribute__((at(0x20000000)));
#elif (defined (__ICCARM__))
#pragma location = 0x20000000
__no_init __IO uint32_t VectorTable[48];
#elif defined   (  __GNUC__  )
__IO uint32_t VectorTable[48] __attribute__((section(".RAMVectorTable")));
#elif defined ( __TASKING__ )
__IO uint32_t VectorTable[48] __at(0x20000000);
#endif

FlagStatus Flag_HTTP, Flag_SMS;
FlagStatus Flag_IP_PORT;

//Quectel 800 -> 600
int main()
{
  uint32_t i = 0; 
  /*------------ Copying Application to vector table ---------------------------*/
  
  
  GPIO_InitTypeDef        GPIO_InitStructure;
  
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOC, ENABLE);
  RCC_AHBPeriphResetCmd(RCC_AHBPeriph_GPIOC,DISABLE);
  
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
  GPIO_InitStructure.GPIO_Pin = PIN_DEVICE_ON; 
  GPIO_Init(PORT_DEVICE_ON, &GPIO_InitStructure);
  
  REG_LM2576(ENABLE); 
  
  __disable_irq();
  //SCB->VTOR = APPLICATION_ADDRESS;
  
  for(i = 0; i < 48; i++)
  {
    VectorTable[i] = *(__IO uint32_t*)(APPLICATION_ADDRESS + (i<<2));
  }
  __enable_irq();
  
  /* RESET the SYSCFG peripheral clock */
  RCC_APB2PeriphResetCmd(RCC_APB2Periph_SYSCFG, ENABLE); 
  
  /* Enable the SYSCFG peripheral clock */
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
  
  /* Remap SRAM at 0x00000000 */
  SYSCFG_MemoryRemapConfig(SYSCFG_MemoryRemap_SRAM);
  
  /* Disable the SYSCFG peripheral clock */
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, DISABLE);
  
  
  
  
  /*----------------------------------------------------------------------------*/   
  INIT_SYSTEM();
  
  /*-------------- CHECK FIRMWARE UPGRADE REGISTER -----------------------------*/
  if((RTC_ReadBackupRegister(RTC_BKP_DR4) == 'P') && Flag_AckDFU == RESET)Flag_AckDFU = SET; 
  
  INIT_APP();                                          
  MEMS_INIT();
  
  //PL_OFF;
  //   Flag_Debug_GPRS = SET;
  //   Flag_LogIn = SET;
  //   Flag_TxENB = SET;
  
  
  //   strcpy(SRVR_IP[0],"45.115.177.37");
  //   SRVR_Port[0]=20095;//45.115.177.37:53390
  //   
  //   strcpy(SRVR_IP[TER],"45.115.177.37");
  //   SRVR_Port[TER]=20098;
  
  
  /*--------------------- Main While Loop --------------------------------------*/  
  while(1)
  {
    
    if(Flag_USN == SET)                                                         // Serial User Login
    {
      Flag_USN = RESET;
      Flag_Serial = SET;
      Serial_PutString_232("OK",3);
      Flag_Serial = RESET;
    }
    if(Flag_Ser_Err == SET)                                                     // Serial Error
    {
      Flag_Ser_Err = RESET;
      Flag_Serial = SET;
      Serial_PutString_232("INVALID ENTRY",3);
      Flag_Serial = RESET;
    }
    if(Flag_RTCSet)    {Flag_RTCSet = RESET;SET_RTC();}                         // Program RTC
    if(Flag_Cold)      {Flag_Cold = RESET;GNSS_PutString("$PSTMCOLD");}         // IRNSS Cold Start
    if(Flag_Warm)      {Flag_Warm = RESET;GNSS_PutString("$PSTMWARM");}         // IRNSS Warm Start
    if(Flag_Hot)       {Flag_Hot  = RESET;GNSS_PutString("$PSTMHOT"); }         // IRNSS Hot Start
    if(Flag_GETIMEI)   {Flag_GETIMEI = RESET; Send_IMEI();}                     // GET NEARBY CELL DATA
    if(Flag_Serial_IAP){Run_IAP();Flag_Serial_IAP = RESET;}                     // RUN SERIAL IAP
    
    
    
    /* New COnfiguration */
    if((Flag_NewConf == SET) || (Flag_SerialConfig == SET))                     
    {
      Flag_NewConf = RESET;
      if(Protocol == BSNL_MH )
      {
        if(strstr((char*)Config_Buffer,"+S*R"))
        {
          Flag_NewConf = SET;
        }
        
      }
      
      /* clean the buffer and in next iteration store them into the buffer */
      if(strstr(Config_Buffer,"QIRD: 0\r")){ Flag_NewConf = RESET; memset(Config_Buffer,0, sizeof(Config_Buffer));}
      else Check_Config();                                                           
      
    }
    else if(Flag_SER_SYNErr == SET)
    {
      Flag_SER_SYNErr = RESET;
      Send_SMS(SYN_ERR,RESET);
    }
    // Enter in Standby mode   
    /* Sleep mode entry */
    if(Flag_STDBY == SET)
    {
      if((TCP_BackCnt[0]    ==  0)  && (TCP_BackCnt[1] == 0) && 
         (RAM_BakCnt[0]     ==  0)  && (RAM_BakCnt[1]  == 0) && 
           (Vehicle.Tamper[0] == '1') && (Flag_Emrgcy    == RESET))
        
      {
        if(ServerHit_Time > 60)
        {
          SET_RTC();
          Flag_STDBY = RESET;
          RTC_WriteBackupRegister(RTC_BKP_DR4,(((RTC_Time.RTC_Hours*3600)+(RTC_Time.RTC_Minutes*60)+RTC_Time.RTC_Seconds) << 8) | 'T');
          RTC_WriteBackupRegister(RTC_BKP_DR2,((ServerHit_Time << 16) | 'S'));  
          if(Flag_SaveODO == SET){Flag_SaveODO = RESET; Write_Oddo();}
          TAKE_FUL_BKP();
          Modem_PutString("AT+CGREG=0");WAIT_MODEM_RESP(5); 
          
          MCU_STNDBY();    
        }
        else 
        {
          if(Current_Hit_Time != StopMode_Time)
          {
            Current_Hit_Time = StopMode_Time;
          }
        }
      }
    }
    
    
    
    /*----------------------------ADC SENSE -------------------------------*/
    if(Flag_SleepMode == RESET && Flag_ReadADC == SET) 
    {
      Flag_ReadADC = RESET;
      LDR         += ADCConvertedValue[1];                                                 // LDR
      PB_Reading  += ADCConvertedValue[3];                                         // PANIC BUTTON VOLTAGE SENSE 
      
      AIN_VOLT[0] += ADCConvertedValue[0];                                         // ANALOG INPUT 2 = AIN2    
      AIN_VOLT[1] += ADCConvertedValue[2];                                         // ANALOG INPUT 1 = AIN1
      AIN_VOLT[2] += ADCConvertedValue[5];                                         // Internal Battery
      AIN_VOLT[3] += ADCConvertedValue[6];                                         // EXTERNAL BATTERY VOLTAGE2  
      AIN_VOLT[4] += ADCConvertedValue[7];                                         //AIN3
      AIN_VOLT[5] += ADCConvertedValue[4];                                         //AIN 4
      
      if(++AIN_Cnt > 9)
      {
        LDR_Volt         = (LDR/10);
        PB_ADC           = (PB_Reading/10);
        
//        Vehicle.AIN2     = (((AIN_VOLT[0]/10.0)*0.0177));//0.0171)+1.3425)+0.8;           //0.0177
//        Vehicle.AIN1     = ((( AIN_VOLT[1]/10.0)*0.0177));//0.0171)+1.3425)+0.8;          //0.0177
//        Vehicle.INT_VOLT = (   AIN_VOLT[2]/10.0) * 0.00119;
//        Vehicle.EXT_VOLT = ((( AIN_VOLT[3]/10.0)*0.0192));
        
        Vehicle.AIN2     = (((AIN_VOLT[0]/10.0)*0.0178468));//0.0171)+1.3425)+0.8;           //0.0177
        Vehicle.AIN1     = ((( AIN_VOLT[1]/10.0)*0.0178468));//0.0171)+1.3425)+0.8;          //0.0177
        Vehicle.AIN3     = ((AIN_VOLT[4]/10.0) * 0.0178468);
        Vehicle.AIN4     = ((AIN_VOLT[5]/10.0) * 0.0178468);
        
        Vehicle.INT_VOLT = (   AIN_VOLT[2]/10.0) * 0.00119;
        Vehicle.EXT_VOLT = ((( AIN_VOLT[3]/10.0) * 0.017839) + 0.7);
        
        /* reset the parameter value */
        AIN_Cnt = LDR = AIN_VOLT[0] = AIN_VOLT[1] = AIN_VOLT[2] =  AIN_VOLT[3] =  AIN_VOLT[4] = AIN_VOLT[5] = PB_Reading = 0;
        /*-----------------   LDR occurance and recovery condition   -----------------*/
        {
          //occurance
          if((Flag_Tampered == RESET) && (LDR_Volt < 1500.0) && (Flag_BoxTemper == RESET))
          {
            
            if(++LDR_Count > 19)
            {
              LDR_Count          = 0;
              
              Flag_BoxTemper     = SET;
              Vehicle.Tamper[0]  = '0';
              
              Flag_MAIN_PKT      = SET;
              Flag_TER_PKT       = SET;
              ServerHit_Time     = 2;
              TER_ServerHit_Time = TER_HitTime + 3;
            }
          }
          
          //Recovery
          else if((Flag_Tampered == SET  ) && (LDR_Volt > 2500.0))
          {
            if(++LDR_Count > 19)
            {
              Flag_Tampered        = RESET; 
              Vehicle.Tamper[0]    = '1';
              LDR_Count            = 0; 
              
              if(Flag_TERServer   == SET)
              {
                Flag_TER_PKT       = SET;
                TER_ServerHit_Time = 3;
                AID                = 59;
              }
            }
          }
          
          else
            LDR_Count = 0;
        }
        
        /*----- INTERNAL BATTERY VOLATAGE ----------------------------------------*/
        if(Vehicle.INT_VOLT > 4.45) Vehicle.INT_VOLT = 8.5 -  Vehicle.INT_VOLT;   // COMPANSATION FOR REG DROP
        
        IBL_V = 3.5 + (0.6 * IBL / 100);
        if(Vehicle.INT_VOLT < IBL_V){if(Vehicle.Batt_Status[0] == '1' && Flag_ValidNetwork){ Flag_BattLo_Alert = SET; Flag_MAIN_PKT = SET; Flag_TER_PKT = SET; Vehicle.Batt_Status[0] = '0'; if(GPRSData.MCC !=0)Gen_PKT(); }; }
        else if(Vehicle.INT_VOLT > (IBL_V+0.1)){ if(Vehicle.Batt_Status[0] == '0' && Flag_ValidNetwork){ Flag_IBVChg = SET; Flag_MAIN_PKT = SET; Flag_TER_PKT = SET;  Vehicle.Batt_Status[0] = '1'; if(GPRSData.MCC !=0)Gen_PKT();};}
        
        if(Vehicle.AIN1 < 3 )Vehicle.AIN1 = 0.0;
        if(Vehicle.AIN2 < 3 )Vehicle.AIN2 = 0.0;
        if(Vehicle.AIN3 < 3 )Vehicle.AIN3 = 0.0;
        if(Vehicle.AIN4 < 3 )Vehicle.AIN4 = 0.0;
        
        if(Vehicle.EXT_VOLT < 8.0)Vehicle.EXT_VOLT = 0.0;
        // if((Vehicle.Battery[0] != 'C') && (Flag_SelfTest == RESET)){Vehicle.EXT_VOLT = 0.0;}
        /**************** EXT BATT CUT OFF CHECK *******************************/      
        if(Flag_Check_EXT_PWR)
        {
          Flag_Check_EXT_PWR = RESET;
          if(Vehicle.EXT_VOLT > 6 && Vehicle.EXT_VOLT < 17){EXT_BATT_END = 10.5; EXT_PWR_FCTR=1;} // EXTERNAL POWER SOURCE 12V BATTERY            
          else if(Vehicle.EXT_VOLT > 17){EXT_BATT_END = 21;  EXT_PWR_FCTR=2;}                     // EXTERNAL POWER SOURCE 24V BATTERY
          EXT_Batt_CutOff = EXT_BATT_END + (4.0 * EXT_PWR_FCTR * (EBL))/100.0;        // SET EXTERNAL BATTERY CUT-OFF VALUE
        }
        /***********************************************************************/
      }
    }
    if(Flag_KeyScan == SET){Flag_KeyScan = RESET;Key_InputScan(); }
    
    /*--------------------- EXTERNAL BATTERY CUT -----------------------------*/      
    if((GPIO_ReadInputDataBit(PORT_IGN,PIN_IGN) == RESET) && Flag_PowerOff == RESET)
    {
      if((Vehicle.EXT_VOLT < EXT_Batt_CutOff && Flag_EXT_Batt_Cut == SET))EBL_Count++;    // CUT THE MAIN SUPPLY OFF 
      else if(Vehicle.EXT_VOLT < EXT_Batt_CutOff)Flag_EXT_Batt_Cut = SET;                   // CHECK EXT. BATTERY HEALTH & SET STATUS 
      else {Flag_EXT_Batt_Cut = RESET; EBL_Count = 0; } 
      
      if(EBL_Count > 9)
      {
        EBL_Count = 10; Flag_PowerOff = SET; REG_LM2576(DISABLE); 
        RTC_WriteBackupRegister(RTC_BKP_DR1,((Frame_Num_TER << 8) | (Flag_PowerOff))); 
      }
    }
    
    /*-------------- SELF TEST FUNTION CAAL TO CHECK DEVICE ----------------------*/    
    if(Flag_SelfTest == SET)
    {
      mSec_Delay(100);
      Serial_PutString_232("TEST MODE ENTERED",3);
      mSec_Delay(100);
      Serial_PutString_232("TEST MODE ENTERED",3);
      
      //  if(Flag_TCPConnect[MAIN]){Flag_TCPConnect[MAIN] = RESET; Modem_PutString("AT+QICLOSE=0");WAIT_MODEM_RESP(2);};
      //  if(Flag_TCPConnect[TER]){Flag_TCPConnect[TER]= RESET; Modem_PutString("AT+QICLOSE=1");WAIT_MODEM_RESP(2);};
      Test_Mode();
      Flag_SelfTest = RESET;
      
    }
    
    /*--------------------------------- NEW SMS-------------------------------*/
    if(Flag_SMSReady == SET || Flag_ChkSMS == SET)                                                    // CHECK SMS READY TO READ 
    {
      if(Flag_AckDFU)
      {
        Flag_AckDFU = RESET;
        
        //SMS ACK
        sprintf(DFU_Mob,"%s",GPRSData.Mobile_No);
        
        Send_SMS(DFU,SET);
        
        //SERVER ACK
        Send_SMS(DFU,RESET);
        Flag_ServerResp[TER] = SET;
        SendResp();
        Serial_PutString_232("UPDGRADE SUCCESS OK",3); 
        RTC_WriteBackupRegister(RTC_BKP_DR4,0);
      };
      
      if(Flag_MsgME){Modem_PutString("AT+CPMS=\"ME\",\"ME\",\"ME\""); WAIT_MODEM_RESP(2);} // SOME TIME MESSAGE GETS DELIVERED TO ME 
      Flag_ChkSMS = RESET;
      Flag_SMSReady = RESET;                                                   // CLEAR FLAG 
      Modem_PutString("AT+CMGF=1");WAIT_MODEM_RESP(2);                         
      mSec_Delay(50);
      memset(GP_Buffer,0,30);
      sprintf((char*)GP_Buffer,"AT+CMGR=%hu",SMS_LOC);
      Modem_PutString(GP_Buffer);WAIT_MODEM_RESP(2);RespCheck = 1;
      if(Flag_MsgME)
      {
        mSec_Delay(1000);
        Modem_PutString("AT+CPMS=\"SM\",\"SM\",\"SM\"");WAIT_MODEM_RESP(2);
        Flag_MsgME = RESET;
      }
    };
    if(Flag_SMSRead){Read_SMS();Flag_SMSRead = RESET;}                         // NEW SMS READ 
    
    if(Flag_SelfTest == RESET)
    {
      if(Flag_KeyScan == SET){Flag_KeyScan = RESET;Key_InputScan();}             // KEY SCAN EVERY 200 MILI SECOND
    }
    
    // Auto Check Message from Server
    if(Flag_ChkSRVR == SET)
    {
      Flag_ChkSRVR = RESET;
      ChkSrv++; if(ChkSrv > 2)ChkSrv = 0;    
      if(Flag_TCPConnect[ChkSrv] == SET)
      {
        memset(CC_Source,0,sizeof(CC_Source));
        Flag_ServerConf[ChkSrv] = SET; Flag_ServerResp[ChkSrv] = RESET; Flag_RecieveCfg = SET;
        //          if(Flag_ServerConf[MAIN] == SET){strcat(CC_Source,&SRVR_IP[MAIN][0]);CC_PORT = SRVR_Port[MAIN];}
        //          else if(Flag_ServerConf[TER] == SET){strcat(CC_Source,&SRVR_IP[TER][0]);CC_PORT = SRVR_Port[TER];}
        //           else if(Flag_ServerConf[EMR] == SET){strcat(CC_Source,&SRVR_IP[EMR][0]);CC_PORT = SRVR_Port[EMR];}
        Data_RcvCnt = 0;
        memset(Recieve_Buffer,0,sizeof(Recieve_Buffer));
        RcvData_Time = 3;
      }
      else ChkSRVR_Time = 2;
    };
    
    /*------------------------EVERY SECOND CYCLE WORK--------------------------*/     
    if((Flag_Second == SET) && (Flag_SleepMode == RESET)) 
    { Second_Timer(); GPRS_Managment(); }                                                       // Every Second Activity
    
    /* System Software Reset */
    if(Flag_SysReset == SET)
    {
      Flag_SysReset = RESET;
      RTC_WriteBackupRegister(RTC_BKP_DR4,(((RTC_Time.RTC_Hours*3600)+(RTC_Time.RTC_Minutes*60)+RTC_Time.RTC_Seconds) << 8) | 'T');
      TAKE_FUL_BKP(); 
      if(Flag_Emrgcy)Save_EMR();
      SYSTEM_SW_RESET;
    };
    
  };// End of for loop
  
  
  
}// End of Main


void CONFIG_OB(void)
{
  Flag_Serial = SET;
  Serial_PutString_232("SETTING OPTION BYTES",3);
  Flag_Serial = RESET;      
  
  FLASH_Unlock();
  FLASH_OB_Unlock();
  FLASH_EraseOptionBytes();
  FLASH_OB_RDPConfig(OB_RDP_Level_1);
  
  /* Enable the pages write protection */
  FLASH_EnableWriteProtection(OB_WRP_Pages0to1 | OB_WRP_Pages2to3 | OB_WRP_Pages4to5 | OB_WRP_Pages6to7 | OB_WRP_Pages8to9);
  FLASH_OB_Lock();
  FLASH_Lock(); 
  
  FLASH_OB_Launch();
  SYSTEM_SW_RESET;
}


void assert_failed(char* file, long line)
{ 
  /* User can add his own implementation to report the file name and line number,
  ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  
  printf("Wrong parameters value: file %s on line %d\r\n", file, line);
  /* Infinite loop */
  while (1)
  {
  }
}
/******************* (C) COPYRIGHT 2015 EDS_INDIA **************END OF FILE****/
