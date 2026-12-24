/******************** (C) COPYRIGHT 2018 EDS-INDIA *****************************
* File Name     : App_RAM.h					       	       *
* Author        : DILEEP SINGH                                                 *
* Date          : 24/01/2018                                                   *
* Description   : This file Define all Variables used                          *
* Revision	: Rev0                                                         *
*******************************************************************************/

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __Application_RAM_H
#define __Application_RAM_H

#define VALID_SIGNAL 10

//extern char VALID_SIGNAL;
#define GPRSBuffer_Size      756
#define Buffsize                16


#define MODEM_INIT           0                                                  // MODEM INITIALIZATION
#define NORMAL               1                                                  // VTS NORMAL RUNNING MODE
#define HLP                     3
#define INT_BATT_END         3.50                                               // INTERNAL BATTERY END VOLTAGE   
#define HLT_time             3600*6                                             // total hours

/*----- FLASH PROGRAMMING FOR WRITTING CONFIG TABLE --------------------------*/
#define StartAddr           ((u32)0x08005000) // With Old Sensorise SIM         // MICRO FLASH START ADDRESS => 24kB
#define EndAddr             ((u32)0x08040000)                                   // MICRO FLASH END ADDRESS => 256 KB 
#define FLASH_PAGE_SIZE     ((u16)0x800)                                        // MICRO FLASH PAGE SIZE => 2KB


/*----- SECONDARY SPI FLASH WRITTING DATA TABLE ------------------------------*/
#define SPIFLASH_CONFIG          0x0000                                         // SPI FLASH CONFIGURATION TABLE FOR BACKUP PACKETS FOR ALL (SERVER 1 ,SERVER 2 & EMERGENCY)  
#define SPIFLASH_BAKUP1          0x1000                                         // SPI FLASH PRIMARY SERVER BACKUP 
#define SPIFLASH_BAKUP2          0x9C5000                                       // SPI FLASH SECONDARY SERVER BACKUP
#define SPIFLASH_BAKUP3          0xFB0000                                       // SPI FLASH EMERGENCY 1 PACKET 
#define SPIFLASH_FOTA            0xF00000                                       // FOR STORE PROGRAM DURING FOTA // address above 15 MB of flash

#define SPIFLASH_CONFIG_ODO      0xFFF000

typedef struct									// DATA STRUCTURE FOR VEHICLE 
  {
      char TagID[14];
    //char HDR[5];
    //char VID[5];                                                               //VENDOR ID
    char VRN[17];                                                               //VEHICLE REGISTRATION NO.
    char Master_No[5][15];                                                         // MASTER NUMBER TO UPDATE/CHANGE CONF
    char Ignition[2];                                                           // IGNITION STATUS 
    char DIN;                                                                   // DIGITAL INPUT BITWISE
    char DOUT;                                                                  // DIGITAL OUTPUT BITWISE 
    char Tamper[2];                                                             // DEVICE TAMPER LDR SENSE 
    char Battery[2];                                                            // BATTERY IN USE
    char Batt_Status[2];                                                        // INTERNAL BATTERY STATUS 
    float AIN1;                                                                 // ANALOG INPUT 1
    float AIN2;                                                                 // ANALOG INPUT 2
    float AIN3;                                                                 // ANALOG INPUT 1
    float AIN4;                                                                 // ANALOG INPUT 2
    float EXT_VOLT;                                                             // EXT BATTERY VOLATGE UPTO 30 VOLT 
    float INT_VOLT;                                                             // INTERNAL BATTERY VOLTAGE 
  }Device_InitTypeDef;
extern Device_InitTypeDef    Vehicle;

extern RTC_TimeTypeDef       RTC_Time;
extern RTC_DateTypeDef       RTC_Date; 

extern __IO uint32_t CaptureNumber, PeriodValue;
extern uint32_t IC1ReadValue1, IC1ReadValue2;
      
extern FlagStatus Flag_OB_APLY,Flag_SysReset,Flag_WLed;    
    
    
extern void Get_HLTH_PKT(void);
extern void TAKE_FUL_BKP(void);

extern FlagStatus
Flag_SETcmd,
Flag_GETcmd,
Flag_CLRcmd;

extern char SourceIP[50],
CC_IP[50];
extern uint16_t SourcePort;

extern FlagStatus
Flag_AMD,
Flag_OA_Packet,
Flag_OA_Srvr,
Flag_1EA,
Flag_HitHealth_Server,
Flag_1EA11,
Flag_1SEM,
Flag_1EMR,
Flag_InitLED,                                                                   // Initial LED Indication
Flag_AckDFU,                                                                    // Acknowledge DFU
Flag_TILT,                                                                      // Flag Tilt
Flag_HB,                                                                        // Harsh Breaking Detected
Flag_HA,                                                                        // Harsh Acc Detected
Flag_RT,                                                                        // Rush Turning Dected
Flag_OVS,                                                                       // Overspeed Dected
Flag_IRNSSFix,                                                                  // IRNSS Fix
Flag_ValidGNSSString,                                                           // GPS STRING RECEOVED IS VALID
Flag_TOW,                                                                       // TOw Function
Flag_GNSS_ENB,                                                                  // GNSS Enabled
Flag_GEOEntry,                                                                  // Geo Entry
Flag_GEOExit,                                                                   // Geo Exit
Flag_OverSpeed,                                                                 // TO SEND OVERSPEED MESSAGE
Flag_DeepSleep,                                                                 // Deep Sleep mode
Flag_SPIOK,                                                                     // SPI FLash OK
Flag_EMG_UK_SMS,                                                                // Emergency UK SMS
Flag_PKTErr,                                                                    // Packet Error
Flag_ACTV,                                                                      // Activation SMS
Flag_HCHK,                                                                      // Health Check
Flag_HealthCheck,                                                               // Health Check SMS
Flag_DFU,                                                                       // DEVICE FIRMWARE UPGRADE 
Flag_OTACFG,                                                                    // OTA Configuration
Flag_ConActivate,                                                               // Flag_Context Active
Flag_DataAck,                                                                   // DATA ACKNOWLEDGE CONNECTION 
Flag_SendData,                                                                  // SEND DATA PACKET
Flag_TILT_Alert,                                                                // Tilt Alert
Flag_FlashError,                                                                // Flasg Error
Flag_MAIN_PKT,                                                                  // Genrate Main Packet
Flag_TER_PKT,                                                                   // Generate Tertiry packet
Flag_Serial,                                                                    // Serial Enabled
Flag_STOPMSG,                                                                   // Stop messages
Flag_Tampered,                                                                  // TAmpred
Flag_BoxTemper,                                                                 // Box Tamper
Flag_ServerConf[3],                                                             // CONFIGURATION SET BY SERVER 
Flag_ServerResp[3],                                                             // RESPONSE TO BY SERVER 
Flag_EA_OFF,                                                                    // Emergency Alarm Off
Flag_SWAP_SAME,                                                                 // Swap for same profile
Flag_SWAPCMD_OK,                                                                // Swap Command Received
Flag_STK_RNR,                                                                   // Socket RNR Response
Flag_GetCGREG,                                                                  // GET GPRS REGISTRATION STATUS
Flag_GPRSTimeFix,                                                               // GPRS CELL TIME RECIEVED 
Flag_Error,                                                                     // DATA UPLOAD ERROR 
Flag_GPRSFix,                                                                   // GPRS is fixed
Flag_GPRSUpdate,                                                                // SERVING GPRS MODEM INTERRUPT REQUEST 
Flag_BoxTemper_Closed,                                                          // Box Closed after tamper
Flag_DT,                                                                        // DEVICE TAMPER = EMERGENCY WIRE CUT
Flag_DTC,                                                                       // DEVICE TAMPER RECOVERED = EMERGENCY WIRE RECONNECTED
Flag_ID,                                                                        // IDLE STATUS INDICATOR
Flag_MEMS_ENB,                                                                  // Mems is Enabled / Mounted
Flag_RnR,                                                                       // REFRESH & RESET 
Flag_SWAP,                                                                      // Profile Swap
Flag_CSQErr,                                                                    // Signal Error
Flag_MAINServer,                                                                // PRIMARY SERVER STATUS
Flag_TERServer,                                                                 // Tertiary Server Status
Flag_EMRServer,                                                                 // Emergency Server Status
Flag_NoResp,                                                                    // MODEM NO RESPONSE FLAG
Flag_ModemRdy,                                                                  // INITIAL MODEM BOOT SUCCESS 
Flag_SocketOpned[3],                                                            // Socket Just Opned
Flag_CloseSocket[3],                                                            // Close Socket
Flag_TCPConnect[3],                                                             // TCP SERVER CONNECTION STATUS
Flag_TCPCloseAfterResp[3],                                                      // SOCKET CLOSED AFTER SENDING RESPONSE
Flag_ModemOK,                                                                   // GPRS SENT COMMAND SUCCESS RESPONSE 
Flag_ValidNetwork,                                                              // VALID NETWORK DETECTED
Flag_WrongIMEI,                                                                 // WRONG IMEI NUMBER 
Flag_APNSet,                                                                    // APN NAME SET 
Flag_CellChange,                                                                // CELL CHANGED 
  Flag_AIN,
  Flag_PWR,
  Flag_GPRS,
Flag_DIN,                                                                       // Check DIN
Flag_DO,                                                                        // Check DOut
Flag_LDR,                                                                       // Check LDR
Flag_CheckLDR1,                                                                 // LDR Testing Cover      
Flag_CheckLDR2,                                                                 // LDR Testing Open
Flag_EWT,                                                                       // Emergency Wire cut alert 
Flag_IgnOn,                                                                     // IGNITION  TURNED ON EVENT
Flag_IgnOff,                                                                    // IGNITION  TURNED OFF EVENT
Flag_Remove,                                                                    // Device Remove
Flag_Power_RNC,                                                                 // Power Re-Connect
Flag_DIN1,                                                                      // MOMENTARY INPUT 1 FLAG
Flag_DIN2,                                                                      // MOMENTARY INPUT 2 FLAG
Flag_DIN3,                                                                      // MOMENTARY INPUT 3 FLAG
Flag_DIN4,                                                                      // MOMENTARY INPUT 4 FLAG
Flag_DIN5,
Flag_EMRGY_TMP,                                                                 // Emergeny Tamper
Flag_mSec,                                                                      // FLAG SET EVERY MILI SECOND 
Flag_INIT,                                                                      // Initialize Flag
Flag_SaveODO,                                                                   // Save Odometer
Flag_H_A_SMS,                                                                   // Sent Heath or Active SMS
Flag_SMS_MBR,                                                                   // SMS Master Battery Remove
Flag_SMS_RNC,                                                                   // SMS Battery Reconnect
Flag_SMS_DT,                                                                    // SMS Device Tamper
Flag_SWAP_ENB,                                                                  // SIM Swapping Anable
Flag_SMS_EMRN,                                                                  // Emergency SMS Numnber
Flag_SMS_EMRF,                                                                  // Emergency SMS
Flag_SMS_OVS,                                                                   // SMS Overspeed
Flag_SMS_TL,                                                                    // SMS Tilt
Flag_SMS_GE,                                                                    // SMS Geo Entry
Flag_SMS_GX,                                                                    // SMS Geo Exit
Flag_Ser_Err,                                                                   // Server Error
Flag_USN,                                                                       // User Number
Flag_SER_SYNErr,                                                                // ServerSync Error
Flag_IRNSS_CMD,                                                                 // IRNSS Command
Flag_CheckNBR,                                                                  // Check Nebourging Cell
Flag_GETMNO,                                                                    // Get MNO
Flag_GETIMEI,                                                                   // Get IMEI No
Flag_Hit_EMRServ,                                                               // Hit Emergeny Server
Flag_STDBY,                                                                     // Flag Standby mode
Flag_GetStatus,                                                                 // GET DEVICE STATUS ALONG WITH VEHICLE 0,1,2,3 : Power On, stationary, moving, internal battery
Flag_Warm,                                                                      // Warm Start
Flag_Cold,                                                                      // Cold Start
Flag_Hot,                                                                       // Hot Start
Flag_NewConf,                                                                   // New Configuration avilable
Flag_SelfTest,                                                                  // ENTER INTO DEVICE TEST MODE 
Flag_BattLo_Alert,                                                              // Battery Alert Set
Flag_EMG_SMS,                                                                   // Emergency SMS
Flag_IBVChg,                                                                    // Internal Battery Volatge Charge
Flag_SysReset,                                                                  // Generate System Reset
Flag_MODULE_M66_RST,                                                            // Reset M66 module
Flag_STK_RPLY,                                                                  // STK reply
Flag_SMSReady,                                                                  // NEW SMS READY TO READ 
Flag_SMSRead,                                                                   // NEW SMS ARRIVED 
Flag_ReadSMSData,                                                               // Read SMS Data
Flag_ChkSMS,                                                                    // CHECK FOR NEW SMS 
Flag_ChkSRVR,                                                                   // Check Data from Server
Flag_MsgME,                                                                     // MESSAGE DELIVERED TO ME 
Flag_IgnOn,                                                                     // Ignition On
Flag_ProgRTC,                                                                   // Program RTC Flag
Flag_ProgDate,                                                                  // Program RTC Date
Flag_DSF_ENB,                                                                   // Deep Sleep Function Enable                                                                  
Flag_POR,                                                                       // Power On Reset  
Flag_EXT_Batt_Cut,                                                              // External Battery Cut
Flag_PowerOff,                                                                  // External Power On or OFF
Flag_Check_EXT_PWR,                                                             // Cur Expeternal Power
Flag_Serial_IAP,                                                                // Serial IAP Request                                                               
Flag_EM_LED,                                                                    // EMERGENCY LED STATUS 
Flag_Emrgcy,                                                                    // EMERGENCY STATUS 
Flag_EA,                                                                        // EMERGENCY ALERT ONLY FOR HEADER & PACKET SHOOT "$EA"
Flag_KeyScan,                                                                   // DIGITAL INPUT SCANNING
Flag_MEMSOK,                                                                    // MEMS-SPI2 CHECK                                            
Flag_HitServ,                                                                   // REQUEST TO HIT TCP SERVER   
Flag_Second,                                                                    // FLAG SET EVERY SECOND
Flag_SleepMode,                                                                 // SLEEP MODE STATUS
Flag_SerialConfig,                                                              // SET CONFIGURATION BY SERIAL 
Flag_ReadADC,                                                                   // Read ADC 
Flag_ReadData,                                                                  // Read Data from GSM buffer like IMEI
Flag_RecieveCfg,                                                                // RECIEVE CONFIGURATION FROM SERVER 
Flag_PWD_Req,                                                                   // Pasword Request
Flag_EP,                                                                        // External Power
Flag_IGN,                                                                       // Flag Ignition On
Flag_TestMode,                                                                  // Test Mode 
Flag_RTCSet,                                                                    // Set RTC Time
Flag_SetIMOB,                                                                   // Set speed based Immobilization
Flag_Proto_CMD,                                                                 // Use to prevent CC_Source_TER form clearing
Flag_BattLo,
Flag_New_IP[3],
Flag_Close_Server[3],
Flag_SERCELL_SET,
Flag_NBRCELL_SET,
Flag_OPR_SET;                                                                    // Battery low Flag

/*----- CHARACTERS -----------------------------------------------------------*/
extern uint8_t 
Hlp_CloseTime,
Reboot_timer,
restartdowncount,
TCP_ClosewaitTime,
commdkey[5],
cckey[5],
commandkey,
cmdindex ,
Timer_FCTRY,
GPS_HH,                                                                         // GPS HH
GPS_MM,                                                                         // GPS_MM
GPS_SS,                                                                         // GPS Second
Loc_PktCnt,                                                                     // Location Packet count for GPS Jump Suppression
ChkSrv,                                                                         // Check 3 server for message
Rcv_CntCR,                                                                      // Count Double CR in receive Message
SMS_ID,                                                                         // SMS ID
FOTA_IMAGE,                                                                     // FOTA IMAGE STATUS
DS,                                                                             // DEVICE STATUS
GS_Time,                                                                        // GET DEVICE STATUS TIMER 
TA,                                                                             // Tilt Alert
MEMS_ID,                                                                        // MEMS ID No
ACC,                                                                            // Acceleration
HA_HB,                                                                          // HA_HB Value
Current_Server,                                                                 // Current Active Server
Connect_Error[3],                                                               // TCP Connect Error
Response_Time[3],                                                               // TCP Command Response Time
TCP_State[3],                                                                   // statet of TCP transmission
SIM_SWAPTimer,                                                                  // SIM Swap in Sec
SIM_Err,                                                                        // SIM error for Auto Swap
Server_AckTime[2],                                                              // TIME GAP BETWEEN CONTINUOUS HITTING HISTORY PACKETS
RAM_BakCnt[3],                                                                  // BACKUP COUNT OF RAM 
RespCheck,                                                                      // CHECK 0X0D FOR SMS RECIEVED 
SMS_LOC,                                                                        // LOCATION OF SMS IN SIM                                                                 
Reg_Error,                                                                      // SIM REGISTRATION ERROR 
GPRS_ModemErr,                                                                  // Modem Registration Error
Modem_NoResp,                                                                   // MODEM NO RESPONSE COUNT
Modem_Restart_timeout,
Speed_Limit,                                                                    // SPEED LIMIT OF VEHICLE 
ChkSMS_Time,                                                                    // SMS CHECK INTERNAL 
ChkSRVR_Time,                                                                   // PERIODIC SERVER CHECK
Reset_SystemTime,                                                               // Reset System in Seconds

Aert_ID,                                                                        // Alert ID No
SP_REQ,                                                                         // Profile Request No
SwapCnt,                                                                        // Unsuccessful SWAP CountSIM_Err,                                                                        // SIM error for Auto Swap
AID,                                                                            // ID
R_ID,                                                                           // R ID
FNC_ID,                                                                         // Fence ID
GEO_Buzz_Time,                                                                  // Geo Buzzer Time
Check_StateCNT,                                                                 // Check State Counter
Check_TowCNT,                                                                   // Check Tow Counter
CMD_Time,                                                                       // Command Tomer
FenceArea,                                                                      // Fence Area
GNSS_Time,                                                                      // GNSS Time
Wake_Mode,                                                                      // Wake Mode
DO_STATUS,                                                                      // DOUT Sttsua
EC200_ONTime,                                                                   // MODEM ON TIME                                                                 
EBL_Count,                                                                      // External Battery low Count
EBL,                                                                            // External Battery Low
EXT_PWR_FCTR,                                                                   // External Power Factor 12 or 24V
Protocol,                                                                       // Slected Protocol
TxData[2],                                                                      // TxData packet
IBL,                                                                            // Internal Battery Low level                                                            
State_Error,                                                                    // State error for VTS
VTS_State,                                                                      // VTS OPERATING STATE
CHRG_Delay,                                                                     // Chraging Start Delay
GET_MEMS,                                                                       // Get Mems Data time interval in mSec
Check_SMSTime,                                                                  // Check SMS Time interval
DIN,                                                                            // Digital Inputs
DOUT,                                                                           // Digital Outputs
EBV_Check,                                                                      // External Battery Check
Low_Battery_CNT,                                                                // Battery low Counter
GPS_Visible_Satellite,                                                          // VISIBLE SATELLITE FROM GPS SATELLITES SYSTEM
IRNSS_Visible_Satellite,                                                        // VISIBLE SATELLITE FROM IRNSS SATELLITES SYSTEM
AIN_Cnt,                                                                        // ANALOG INPUT AVERAGE COUNTER   
LDR_Count,                                                                      // LDR ADC VALUE SAMPLE COUNTS
IRNSS_HangTime,                                                                  // Check GNSS Fail time
RcvData_Time,                                                                   // Receive Configuration time out
Sim_Id,RTC_Counter;

extern uint16_t
CC_PORT,
Health_Srvr_ReloadTime,
Data_RcvCnt,                                                                    // RECIEVE DATA COUNT FROM SERVER 
Idle_Time,                                                                      // Ideal Time
Send_BKPTime[2],                                                                // BAckup Time
PB_ADC,                                                                         // PB_ADC,
EMG_Button_Press,                                                               // Emergency Button Press
STNDBY_WAITTime,                                                                // Standby Wait Time
counter2,                                                                       // Counter for MEMS
ACTUAL_PY,                                                                      // Atucal PY
ACTUAL_RX,                                                                      // Actual Rx
OFFSET_X,                                                                       // Offset X
OFFSET_Y,                                                                       // Offset Y
Cell_CheckTime,                                                                 // Neboughring cell check
Time2Sleep,                                                                     // Time to Sleep
IDL_Time,                                                                       // Ideal Time
HLTH_FRQ,                                                                       // Health packet Frq
HLTH_TIMER,                                                                     // Health Timer
TCP_BackCnt[3],                                                                 // DATA BACKUP COUNTER SAVE AS HISTORY ON FLASH 
SRVR_Port[3],                                                                   // TCP PORT                                                                    
Active_Time,                                                                    // ACTIVE TIME FOR SERVER HITTING 
StandBy_Time,                                                                   // STANDBY TIME FOR SERVER HITTING                                                               
Trans_Time,                                                                     // Transfer Time                                                                 
ED_Time,                                                                        // Emergency Disable TIme
ED_Timer,                                                                       // Emergency Disb Timer
StopMode_Time,                                                                  // Stop Mode Timer
TER_ServerHit_Time,                                                             // Ter Server Hit Time                     
TER_HitTime,                                                                    // Ter Hit Time
EMRGY_BKP_No,                                                                   // Emergency Backup time
EMRGY_PKTHit_Time,                                                              // Emergency Pakt Time
ES_Time,                                                                        // ES Time
SMS_FAllBack_Check,                                                             // SMS Fall Back
GPRS_Count,                                                                     // GPRS DATA COUNTER 
ServerHit_Time,                                                                 // Server Hit Time
RT,                                                                             // Rush Timer
Temp_Dist,                                                                      // Temporary Distance
OVS_Time,                                                                       // OVER SPEED DETECT TIME CYCLE 
OVS_DeadTime,                                                                   // overspeed dead time
OVS_Buzz_Timer,                                                                 // Over speed Buzzer Time
IRNSS_FailTime,                                                                 // IRNSS Fail time
SRVR_Port[3],                                                                   // Server Ports
EMG_Button_Press,                                                               // Emergency Button pressed
TER_HitTime,                                                                    // Tertiry hit Time
TER_ServerHit_Time,                                                             // Tertery Server Hit Time
Time2SleepAgain,                                                                // time to Sleep
SleepAgainTime,                                                                 // Sleep Again after
GP_Counter,                                                                     // Gneriric Counter
EMG_BP_FREQ,                                                                    // Emergency Time out
EMG_WC_Timeout,                                                                 // EMERGENCY WIRECUT DETECTION
Current_Hit_Time,                                                          // CURRENT HITTING TIME ACTIVE/NORMAL/STANDBY
No_Hit_Time,                                                                    // TIME COUNTS IN SECONDS UNTILL SUCCESSFULLY UPLOADING DATA
Sec_Tick,mSec_Tick,                                                                       // Milli Second Ticks
TLT_Buzz_Timer,                                                                 // Tilt Buzzer Time
Buzz_Tim,                                                                       // Buzzer TIme
AM_TimeOut;                                                                     // Active Mode Time out to Sleep                                                                    

extern int32_t
X,                                                                              // G Force X
Y,                                                                              // G Force Y
Z,                                                                              // G Force Z
P_Y,                                                                            // P Force X
R_X,                                                                            // R X
Py,                                                                             // P y
Rx;                                                                             // pxFrame_Num,                                                                      // Frame Number

extern uint32_t
Frame_Num,                                                                      // Frame Number
Frame_Num_TER,                                                                  // Ter Frame Number
DeepSleepFreq,                                                                  // Deep Sleep Timer
PB_Reading,                                                                     // Panic button ADC reading                                                                   
LDR,                                                                            // LDR ADC reading
AIN_VOLT[6];                                                                    // ANALOG INPUT FOR ADC READING 
 
extern float
Avg_Speed,                                                                      // Average Speed
Accel_WK_Thrs,                                                                  // Acc Threshold
Gx,                                                                             // Gx Value
Gy,                                                                             // Gy Value
Gz,                                                                             // Gz Value
Last_xg,                                                                        // Last xg
X_AVG,                                                                          // Average X+
Y_AVG,                                                                          // Average Y+
Z_AVG,                                                                          // Average Z+
X_avg,                                                                          // Average X-
Y_avg,                                                                          // Average Y-
Z_avg,                                                                          // Average Z-
x_g,                                                                            // X-g
y_g,                                                                            // Y-g
z_g,                                                                            // Z-g
pitch,                                                                          // Pitch
roll,                                                                           // Roll
HA_DataX,                                                                       // HA-X
HA_LastDataX,                                                                   // HA last Data
HA_DataY,                                                                       // HA-Y
HA_LastDataY,                                                                   // HA Last Data
HB_DataX,                                                                       // HB X
HB_LastDataX,                                                                   // HB Last Data
HB_DataY,                                                                       // HB Y
HB_LastDataY,                                                                   // HB Last Data
RT_Data,                                                                        // RT Data
RT_LastData,                                                                    // RT Last Data

IBL_V,                                                                          // Internal Battery Low Level
Prev_lat,                                                                       // Previous Latitude
Prev_lon,                                                                       // Previous Longitude
HB,                                                                             // HARSH BREAKING 
HA,                                                                             // Harsh Acceleration
loc_float,                                                                      // Location FLoat 
Last_Angle,                                                                     // Last Angle
Current_Angle,                                                                  // Current Angle
Mems_Last_Speed,                                                                // MEMS Last Speed
Geo_Lat,                                                                        // CURRENT GEO LATITUDE 
Geo_Long,                                                                       // CURRENT GEO LONGITUDE
Pkt_Lat,                                                                        // CURRENT GEO LATITUDE 
Pkt_Long,                                                                       // CURRENT GEO LONGITUDE
Current_Speed,                                                                  // Current Speed
Last_Speed,                                                                     // Last Speed
Old_Lat,                                                                        // Old Latitude
Old_Long,                                                                       // Old Longitude
LDR_Volt;                                                                       // LDR Voltage
 
 
extern char
*SPtr,                                                                           // Generic Pointer
*DPtr,
OA_Packet[500],

Date[10],                                                                       // System Date
GP_Buffer[256],                                                                  // General buffer
TCP_ServerData[256],                                                            // TCP Server Data packet
CC_Source[200],                                                                  // Config Source
CC_Source_TER[200],                                                              // Conf Source Ter
SW_Ver[10],                                                                     // CURRENT SOFTWARE VERSION
SW_VER[10],                                                                     // NEXT SW Version
Config_Buffer[2310],                                                            // Configuration Data Buffer
Last_HitTime[3][3],                                                             // Last hit Time
PWD_IN[5],                                                                      // Password
GPRS_Buffer[GPRSBuffer_Size],                                                   // GPRS DATA BUFFER 
GPRS_MsgBuffer[256],                                                            // GPRS MESSAGE BUFFER FOR SMS OR CONFIG                    
GPRS_SendBuffer[512],                                                           // GENERAL PURPOSE GPRS SEND BUFFER 
DFU_Mob[16],                                                                    // DFU REQUESTING MOBILE NUMBER 


Reply_No[15],                                                                   // Reply Number
Random_Code[7],                                                                 // Random Mnumber
RESP_BUFFER[256],                                                               // Response Buffer
HP_BUFFER[2][128],                                                                 // HP data Buffer
EM_BUFFER[256],                                                                 // Emergency Buffer
RAM_BACKUP[3][Buffsize][256],                                                         // INITIAL BACKUP OF PACKETS ON RAM                            
TCP_BACKUP[256],                                                                // PACKET DATA BACKUP BUFFER 

GNSS_Buffer[256],                                                               // BUFFER TO CHECK GNRMC STRING 
IRNSS_Buffer[101],                                                              // BUFFER TO CHECK IRRMC STRING 
Rcv_GNGGA[100],                                                                 // RECEIVED GGA STRING FROM GPS
Rcv_IRNGGA[100],                                                                // RECEIVED GGA STRING FROM GPS
Rcv_GSA[100],                                                                   // RECEIVED GSA STRING FROM GPS
Rcv_GN_RMC[100],                                                                // RECEIVED GNSS RMC STRING FROM GPS
Rcv_IR_RMC[100],                                                                // RECEIVED IRNSS RMC STRING FROM GPS
OS_Value[7],                                                                    // Overspeed Value
OS_LAT[15],                                                                     // Overspeed Latitude
OS_LON[15],                                                                     // overspeed longitude
SRVR_IP[3][50],                                                                 // TCP SERVER IP 
Recieve_Buffer[2310],                                                           // Receive Data Buffer
SER_PWD[12],
SER_USN[12];

extern volatile unsigned short
ADCConvertedValue[8];                                                           // 6 ADC CHANNEL BUFFER  CH0 - AIN1, CH1- AIN2, CH2 - EXT BATTERY, CH3 - INT BATTERY VOLT  

extern float
EXT_Batt_CutOff,
EXT_BATT_END;

/*----- NO INITIALIZE VARIABLES ----------------------------------------------*/
extern __no_init FlagStatus 
Flag_OP1_pending,
Flag_SrvrLgn[2],                                                                   // Server Login
Flag_SIM2,                                                                      // Second SIM
Flag_OFFGNSS,                                                                   // Off GNSS
Flag_TxENB,                                                                     // Serial Transfer Enable
Flag_LogIn,                                                                     // Serial Login Ok
Flag_Debug_GNSS,                                                                // GNSS Debug Enable
Flag_Debug_GPRS,                                                                // GPRS Debug Enable
Flag_DS_RM;                                                                     // Deepsleep Mode

extern __no_init
char
Last_Lat[25],                                                                   // Last Latitude
Last_Lon[25],                                                                   // Last longitude
OFF_LAT[25],                                                                    // GNSS LATITUDE WHEN IGNITION OFF
OFF_LON[25],                                                                    // Off Longitude
IMEI[16];                                                                       // IMEI Number                                                               

extern __no_init
unsigned short 
MTR;                                                                            // TRIP MILI UNIT IN METER

extern __no_init
unsigned int
KM,                                                                              // KM Travel
DSC;                                                                            // Deep Sleep Counter


#endif