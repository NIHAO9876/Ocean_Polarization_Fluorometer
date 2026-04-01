#pragma once

using namespace std;

#define uint				unsigned int
#define ushort				unsigned short 
#define uchar				unsigned char

typedef unsigned long long	u64;
typedef unsigned int		u32;
typedef unsigned short		u16;
typedef unsigned char		u8;

#define REMOTE_IP				"192.168.5.8"
#define REMOTE_PORT_REG			30000
#define REMOTE_PORT_STREAM		30001


typedef bool(*ON_RECV_EVENT)(char* data, int size);

typedef void(*ON_RS232_RECV_EVENT)(uchar data);
typedef void(*ON_RS485_RECV_EVENT)(uchar data, string id, uchar commandCode);




//-------------------------------------------------------------------------------------
// REG ADDR
//-------------------------------------------------------------------------------------

enum API_STATUS
{
	OK = 0,

	ERR_REG_DISCONNECT = -1,		//���ӿ��Ĵ���TCP������ʧ��
	ERR_STREAM_DISCONNECT = -2,		//���ӿ�������TCP������ʧ��
	ERR_REG_UNCONNECTED = -3,		//δ���ӼĴ���TCP������
	ERR_STREAM_UNCONNECTED = -4,	//δ����������TCP������

	ERR_REG_WR = -5,				//
	ERR_REG_RD = -6,				//
	ERR_REG_RD_TIMEOUT = -7,		//
	ERR_REG_RD_DATA = -8,			//
	ERR_REG_WR_STREAM = -9,			//
	ERR_STREAM_RD_TIMOUT = -10,		//

	ERR_PARAM = -11,				//����������Ҫ��
	ERR_SDCARD_READ_BUSY = -12,		//
	ERR_ADC_BUSY = -13,				//
	ERR_ADC_RUNNING = -14,

	ERR_Exception = -15,
};







//-------------------------------------------------------------------------------------
// REG ADDR
//-------------------------------------------------------------------------------------

//CMD
#define CMD_PL_RD						0x0
#define CMD_PL_WR						0x1
#define CMD_PS_RD						0x2
#define CMD_PS_WR						0x3

#define CMD_RS232_DAT_STREAM			0x4
#define CMD_RS485_DAT_STREAM			0x5

/// PS
#define REG_XADC_TEMP					1
#define REG_FLASH_SAVE					5

#define REG_RS232_BAUDS					10
#define REG_RS485_BAUDS					11
#define REG_RS485_TX_STATUS				12

#define REG_ADC_CALIB_READ				20 	//[6:4]:ch
#define REG_ADC_CALIB_K					21	//
#define REG_ADC_CALIB_B					22	//

#define REG_PS_RD_SDCARD_ADDR		    200
#define REG_PS_RD_SDCARD_SIZE		    202
#define REG_PS_RD_SDCARD_ONCE		    203
#define REG_PS_RD_SDCARD_RECV_READY		204
#define REG_PS_RD_SDCARD_RECV_CANCEL	205

#define REG_PS_RD_REALTIME_ADDR			210
#define REG_PS_RD_REALTIME_ADDR2		211
#define REG_PS_RD_REALTIME_SIZE			212
#define REG_PS_RD_REALTIME_ONCE			213
#define REG_PS_RD_REALTIME_RECV_READY	214
#define REG_PS_RD_REALTIME_RECV_CANCEL	215



/// PL
#define REG_PL_DAC_VAL					2


//DDR3
#define REG_PL_DDR3_WR_ADDR 			100
#define REG_PL_DDR3_WR_BYTE				101
#define REG_PL_DDR3_WR_TIMEOUT			102

#define REG_PL_DDR3_UP_STOP				103
#define REG_PL_DDR3_UP_ADDR1			104
#define REG_PL_DDR3_UP_ADDR2			105
#define REG_PL_DDR3_UP_BYTE				106
#define REG_PL_DDR3_UP_TIMES			107
#define REG_PL_DDR3_UP_TIMEOUT			108

#define PL_DDR3_UP_STOP_1				(1)
#define PL_DDR3_UP_STOP_0				(0)

//ADC
#define REG_PL_ADC_CTRL					200
#define REG_PL_ADC_CH_SELECT			201
#define REG_PL_ADC_SAMPLE_CNT			202
#define REG_PL_ADC_DEBUG_VAL12			203
#define REG_PL_ADC_DEBUG_VAL34			204
#define REG_PL_ADC_DEBUG_VAL56			205
#define REG_PL_ADC_DEBUG_VAL78			206

#define REG_PL_ADC_SUB_OFFSET			207

#define REG_PL_ADC_CYCLE				208 // 12bit   Fadc = 120M / value	(value_min : 60)
#define REG_PL_ADC_REFBUF				209	// 0:ext 1:in

#define REG_PL_ADC_CALIB_CTRL			210	// [6:4]ch   [0]set
#define REG_PL_ADC_CALIB_K				211
#define REG_PL_ADC_CALIB_B				212



#define PL_ADC_STOP_1					(1)
#define PL_ADC_STOP_0					(0)

#define PL_ADC_SD_WR_EN					(1<<2)
#define PL_ADC_DDR3_UP_EN				(1<<3)


//SD
#define REG_PL_SD_CTRL					300

#define REG_PL_SD_WR_STOP				301
#define REG_PL_SD_WR_ADDR				302
#define REG_PL_SD_WR_ONCE				303
#define REG_PL_SD_WR_TOTAL				304

#define REG_PL_SD_RD_ADDR				305
#define REG_PL_SD_RD_TOTAL				306


#define PL_SD_STOP_1					(1)
#define PL_SD_STOP_0					(0)

//
#define REG_PL_SD_STATUS				350
#define REG_PL_SD_WR_OK_ADDR			351
#define REG_PL_SD_WR_STATUS				356


//PWM
#define REG_PWM_PERIOD					500
#define REG_PWM_WIDTH					508


//RUN
#define  REG_PL_RUN						600

#define  PL_RUN_START_1					(1)
#define  PL_RUN_START_0					(0)
#define  PL_RUN_SD_WR_EN				(1<<8)
#define  PL_RUN_SD_RD_EN				(1<<9)
#define  PL_RUN_ADC_EN					(1<<10)
#define  PL_RUN_DDR3_RD_EN				(1<<11)
#define  PL_RUN_DDR3_UP_EN				(1<<12)
