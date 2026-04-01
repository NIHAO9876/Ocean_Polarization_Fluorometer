#pragma once
#include "RegClient.hpp"
#include "StreamClient.hpp"
#include<stdio.h>
#include<stdlib.h>
#include<iostream>
#include<fstream>
#include<mutex>
#include<regex>
#include"PolarizaV2.hpp"
#include"crc.h"

#include"Python.h"
//#include"initconfig.h"
//#include"pystate.h"

#include<unistd.h>

#include<sys/stat.h>
#include<sys/types.h>
//#include"unistd.h"

//#include<atlstr.h>

#include<ctime>

//////////////////////led
//#include<stdio.h>
//#include<stdlib.h>
//#include <unistd.h>
//#include <sys/types.h>
//#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
/////////////////////

using namespace std;

class machine
{
public:
    machine();
    ~machine();
public:
    static bool InitialSetting();
    static bool Open();
    static bool DataGettingReady();
    static bool IsCycle();
    static void strategy();
    static bool ADC_Stop();
    static void Close();
    static void FreeMachine();
    static bool ContactTest();
    static bool OFF_ON();

private:
    static int ADC_SetRate(uint rate);
    static int ADC_Start(uint mode, uint offset, uint length, ON_RECV_EVENT on_recv_event, uint on_recv_size = 1024 * 1024);

public:
    static string match(char c[], char d[]);
    static string match_(string s);
    static bool Case1();
    static void Case2();
    static void Case3();
    static void pzInformationTransformation(int checkedNum);
    //int Sdcard_Status(uint* card_size, bool* card_detect, bool* card_init_ok);
    static uint ReadPLReg(uint addr);
    static int PWM_Set(uint id, uint period, uint width);
    static void WritePLReg(uint addr, uint data);
    static int RS232_SetBauds(uint val);
    static int RS485_SetBauds(uint val);
    static void WritePSReg(uint addr, uint data);
    static int RS485_SetTxMode(bool b);
    static int RS485_SenBytes(uchar* data, int size);
    static int DAC_Write(uint val);
    static int DAC_Read(uint* val);
    static void Flash_Write();
    static void RS485_SetRecvEvent(string id, uchar commandCode);
    static void GetAngleEvent(uchar ptr, string id, uchar commandCode);

    static void MotorTwoRun(double Anglepz1, double Anglepz2);
    static void m_Btn_setZero();
    static void m_Btn_setRotationangle();
    static void m_Btn_returnZero();
    static void m_Btn_setZero2();
    static void m_Btn_setRotationangle2();
    static void m_Btn_returnZero2();
    static void m_Btn_DAC_W();
    static int m_Btn_DAC_R();
    static void m_Btn_PWM_W0();
    static void PwmSet(uint id);

    static void GetEightChannelDataArray(ushort* recv_data);
    static void SaveThread();
    static void Compute();
    static bool On_Recv_Eventpz(char* ptr, int size);

public:
    static shared_ptr<RegClient> regClient;
    static shared_ptr<StreamClient> streamClient;
    //static RegClient* regClient;
    //static StreamClient* streamClient;

    static atomic_bool regConnected;
    static atomic_bool streamConnected;

    static atomic_bool Sdcard_Read_Busy;
    static atomic_bool ADC_Busy;
    static atomic_bool ADC_Running;
    static atomic_uint SdCardTotalSector;
    static atomic_uint ADC_CH;
    static atomic_uint ADC_CH_SELECT;
    static atomic_uint SD_SECTOR_OFFSET;
    static atomic_uint MODE_SD_WR;
    static atomic_uint MODE_DDR3_UP;

    static atomic_int CH;//CH is always 8
    static int CHNeed[8];
    static atomic_int CHNeedNum;
    static int CHUpload[8];
    static atomic_uint Offset_K;
    static atomic_uint Length_K;
    static int once_size;
    static int once_data_count_small;
    static atomic_uint TotalSector;
    static atomic_uint MaxK;
    static atomic_uint Num_pzRate;

    static atomic_bool recv_busy;
    static atomic_int recv_n;
    static atomic_int recv_plot_length;

    static ushort* recv_data;
    static atomic_bool Is_Have_Data;

    static const char* initialFileName;
    static atomic_int countBegin;
    static atomic_int countEnd;
    static atomic_bool Is_On_Recv_Stop;
    static atomic_bool Is_Once_recv_Finished;
    static atomic_bool Is_smallerOnce_Save_finished;
    static atomic_bool Is_smallerOnce_Compute_finished;
    static atomic_uint Num_pzMode;
    static atomic_int m_Num_DAC;
    static atomic_int m_Num_PWM_P0;
    static atomic_int m_Num_PWM_W0;
    static atomic_int setCurrentPositonAsZero;
    static atomic_int returnToZero;
    static atomic_int setCurrentPositonAsZero2;
    static atomic_int returnToZero2;
    static double rotationAngle;
    static double rotationAngle2;
    static atomic_int Cmb_MotorType;
    static atomic_int pzChecked[100];
    static atomic_int pzCheckedNum;
    static atomic_int Num_pzTimes;
    static atomic_int InfiniteCycle;
    static string pzITname;
    static double pzITangle1;
    static double pzITangle2;
    static string pzITtype;

    static ushort* ch1;
    static ushort* ch2;
    static ushort* ch3;
    static ushort* ch4;
    static ushort* ch5;
    static ushort* ch6;
    static ushort* ch7;
    static ushort* ch8;

    static ushort* Ch1;
    static ushort* Ch2;
    static ushort* Ch3;
    static ushort* Ch4;
    static ushort* Ch5;
    static ushort* Ch6;
    static ushort* Ch7;
    static ushort* Ch8;
    static char* saveFilePath;
    static char* resultSavePath;
    static char* classificationResultsSavePath;
    static char* cModuleFileName1;
    static char* cModuleFileName2;
    static char* cModuleFileName3;
    static char* cModuleFileName4;
    static char* cModuleFileName5;
    static char* cModuleFileName6;
    static char time_save[50];
    static char time_compute[50];
    static atomic_int times;
    static int amount;
    static ushort* chan;
    static int number;
    static atomic_bool recv_string_begin;
    static atomic_int num_char;
    static atomic_ushort angle_low;
    static atomic_ushort angle_high;
};

machine::machine()
{

}

machine::~machine()
{

}

shared_ptr<RegClient> machine::regClient;
shared_ptr<StreamClient> machine::streamClient;
//RegClient* machine::regClient;
//StreamClient* machine::streamClient;

atomic_bool machine::regConnected;
atomic_bool machine::streamConnected;

atomic_bool machine::Sdcard_Read_Busy;
atomic_bool machine::ADC_Busy;
atomic_bool machine::ADC_Running;
atomic_uint machine::SdCardTotalSector;
//atomic_uint machine::ADC_CH;
atomic_uint machine::ADC_CH_SELECT;
atomic_uint machine::SD_SECTOR_OFFSET;
atomic_uint machine::MODE_SD_WR;
atomic_uint machine::MODE_DDR3_UP;

atomic_int machine::CH;
int machine::CHNeed[8];
atomic_int machine::CHNeedNum;
int machine::CHUpload[8];
atomic_uint machine::Offset_K;
atomic_uint machine::Length_K;
int machine::once_size;
int machine::once_data_count_small;
atomic_uint machine::TotalSector;
atomic_uint machine::MaxK;
atomic_uint machine::Num_pzRate;


atomic_bool machine::recv_busy;
atomic_int machine::recv_n;
atomic_int machine::recv_plot_length;

ushort* machine::recv_data;
atomic_bool machine::Is_Have_Data;

const char* machine::initialFileName;
atomic_int machine::countBegin;
atomic_int machine::countEnd;
atomic_bool machine::Is_On_Recv_Stop;
atomic_bool machine::Is_Once_recv_Finished;
atomic_bool machine::Is_smallerOnce_Save_finished;
atomic_bool machine::Is_smallerOnce_Compute_finished;
atomic_uint machine::Num_pzMode;

atomic_int machine::m_Num_DAC;
atomic_int machine::m_Num_PWM_P0;
atomic_int machine::m_Num_PWM_W0;
atomic_int machine::setCurrentPositonAsZero;
atomic_int machine::returnToZero;
atomic_int machine::setCurrentPositonAsZero2;
atomic_int machine::returnToZero2;
double machine::rotationAngle;
double machine::rotationAngle2;
atomic_int machine::Cmb_MotorType;
atomic_int machine::pzChecked[100];
atomic_int machine::pzCheckedNum;
atomic_int machine::Num_pzTimes;
atomic_int machine::InfiniteCycle;
string machine::pzITname;
double machine::pzITangle1;
double machine::pzITangle2;
string machine::pzITtype;

ushort* machine::ch1 = nullptr;
ushort* machine::ch2 = nullptr;
ushort* machine::ch3 = nullptr;
ushort* machine::ch4 = nullptr;
ushort* machine::ch5 = nullptr;
ushort* machine::ch6 = nullptr;
ushort* machine::ch7 = nullptr;
ushort* machine::ch8 = nullptr;

ushort* machine::Ch1 = nullptr;
ushort* machine::Ch2 = nullptr;
ushort* machine::Ch3 = nullptr;
ushort* machine::Ch4 = nullptr;
ushort* machine::Ch5 = nullptr;
ushort* machine::Ch6 = nullptr;
ushort* machine::Ch7 = nullptr;
ushort* machine::Ch8 = nullptr;

char* machine::saveFilePath = nullptr;
char* machine::resultSavePath = nullptr;
char* machine::classificationResultsSavePath = nullptr;
char* machine::cModuleFileName1 = nullptr;
char* machine::cModuleFileName2 = nullptr;
char* machine::cModuleFileName3 = nullptr;
char* machine::cModuleFileName4 = nullptr;
char* machine::cModuleFileName5 = nullptr;
char* machine::cModuleFileName6 = nullptr;
char machine::time_save[50];
char machine::time_compute[50];
atomic_int machine::times;
int machine::amount;
ushort* machine::chan = nullptr;
int machine::number;
atomic_bool machine::recv_string_begin;
atomic_int machine::num_char;
atomic_ushort machine::angle_low;
atomic_ushort machine::angle_high;

bool machine::InitialSetting()
{
    saveFilePath = new char[100];
    resultSavePath = new char[100];
    classificationResultsSavePath = new char[100];
    cModuleFileName1 = new char[100];
    cModuleFileName2 = new char[100];
    cModuleFileName3 = new char[100];
    cModuleFileName4 = new char[100];
    cModuleFileName5 = new char[100];
    cModuleFileName6 = new char[100];
    regConnected = false;
    streamConnected = false;
    Sdcard_Read_Busy = false;
    ADC_Busy = false;
    ADC_Running = false;
    SdCardTotalSector = 0;
    //ADC_CH = 8;
    SD_SECTOR_OFFSET = 0;
    MODE_SD_WR = 0;
    MODE_DDR3_UP = 0;
    Offset_K = 0;
    Length_K = 0;
    TotalSector = 0;
    MaxK = 0;
    Num_pzRate = 0;
    recv_busy = false;
    recv_n = 0;
    recv_plot_length = 1 * 1024 * CH;
    recv_data = nullptr;
    //recv_size = 0;
    Is_Have_Data = false;
    Is_On_Recv_Stop = false;
    Is_Once_recv_Finished = false;
    Is_smallerOnce_Save_finished = true;
    Is_smallerOnce_Compute_finished = true;
    recv_string_begin = false;
    num_char = 0;

    //读取配置文件，初始化参数
    //const char* initialFileName = "C:\\Users\\lxg\\Documents\\Myfiles\\1x8\\InitialSettings.txt";
    ifstream infile;
    infile.open(initialFileName, ios::in);
    if (!infile.is_open())
    {
        cout << "��ȡ�ļ�ʧ��" << endl;
        return false;
    }
    char buf[1024];
    int i = 1;
    int length;
    float res;
    
    //char text0[] = "number";
    char text1[] = "Num_pzMode";
    char text2[] = "Length_K";
    char text3[] = "Num_pzRate";
    char text4[] = "m_Num_DAC";
    char text5[] = "m_Num_PWM_P0";
    char text6[] = "m_Num_PWM_W0";
    char text7[] = "setCurrentPositonAsZero";
    char text8[] = "setCurrentPositonAsZero2";
    char text9[] = "returnToZero";
    char text10[] = "returnToZero2";
    char text11[] = "rotationAngle";
    char text12[] = "rotationAngle2";
    char text13[] = "Cmb_MotorType";
    char text14[] = "Cklb_pz";
    char text15[] = "Num_pzTimes";
    char text16[] = "InfiniteCycle";
    char text17[] = "saveFilePath";
    char text18[] = "resultSavePath";
    char text19[] = "CHNeed";
    char text20[] = "cModuleFileName1";
    char text21[] = "cModuleFileName2";
    char text22[] = "cModuleFileName3";
    char text23[] = "cModuleFileName4";
    char text24[] = "cModuleFileName5";
    char text25[] = "cModuleFileName6";
    char text26[] = "classificationResultsSavePath";
    char buff[100];

    while (infile.getline(buf, sizeof(buf)))
    {
    	for(int i=0;i<strlen(buf);i++)
    	{
    		if(buf[i]=='\n'||buf[i]=='\r')
    		{
    			buf[i]='\0';
    		}
    	}
        //if (match(buf, text0) != "unmatch")
        //{
        //    strcpy(buff, match(buf, text1).data());
        //    number = std::atoi(buff);
        //}
        if (match(buf, text17) != "unmatch")
        {
            strcpy(saveFilePath, match(buf, text17).data());
            saveFilePath[match(buf, text17).length()] = '\0';
        }
        if (match(buf, text18) != "unmatch")
        {
            strcpy(resultSavePath, match(buf, text18).data());
            resultSavePath[match(buf, text18).length()] = '\0';
        }
         if (match(buf, text26) != "unmatch")
        {
            strcpy(classificationResultsSavePath, match(buf, text26).data());
            classificationResultsSavePath[match(buf, text26).length()] = '\0';
        }
        if (match(buf, text19) != "unmatch")
        {
            string s = match(buf, text19);
            string str = match_(s);
            str += ',';
            vector<double> ret;
            while (str.length())
            {
                int nextPos = str.find_first_of(',');
                string sub = str.substr(0, nextPos);
                char buff[100];
                strcpy(buff, sub.data());
                ret.push_back(atof(buff));
                str = str.substr(nextPos + 1, str.size() - nextPos);
            }
                int n = 0;
                cout << "CHNeed:";
                while (n < ret.size())
                {
                    CHNeed[n] = ret[n];//所有已指定的所需通道的编号存放在CHNeed数组中
                    cout << CHNeed[n] << " ";
                    n++;
                }
                CHNeed[n] = '\0';
                CHNeedNum = n;
                cout<<endl;
        }
        if (match(buf, text1) != "unmatch")
        {
            strcpy(buff, match(buf, text1).data());
            Num_pzMode = std::atof(buff);
        }
        if (match(buf, text2) != "unmatch")
        {
            strcpy(buff, match(buf, text2).data());
            Length_K = std::atof(buff);
        }
        if (match(buf, text3) != "unmatch")
        {
            strcpy(buff, match(buf, text3).data());
            Num_pzRate = std::atof(buff);
        }
        if (match(buf, text4) != "unmatch")
        {
            strcpy(buff, match(buf, text4).data());
            m_Num_DAC = std::atof(buff);
        }
        if (match(buf, text5) != "unmatch")
        {
            strcpy(buff, match(buf, text5).data());
            m_Num_PWM_P0 = std::atof(buff);
        }
        if (match(buf, text6) != "unmatch")
        {
            strcpy(buff, match(buf, text6).data());
            m_Num_PWM_W0 = std::atof(buff);
        }
        if (match(buf, text7) != "unmatch")
        {
            strcpy(buff, match(buf, text7).data());
            setCurrentPositonAsZero = std::atof(buff);
        }
        if (match(buf, text8) != "unmatch")
        {
            strcpy(buff, match(buf, text8).data());
            setCurrentPositonAsZero2 = std::atof(buff);
        }
        if (match(buf, text9) != "unmatch")
        {
            strcpy(buff, match(buf, text9).data());
            returnToZero = std::atof(buff);
        }
        if (match(buf, text10) != "unmatch")
        {
            strcpy(buff, match(buf, text10).data());
            returnToZero2 = std::atof(buff);
        }
        if (match(buf, text11) != "unmatch")
        {
            strcpy(buff, match(buf, text11).data());
            rotationAngle = std::atof(buff);
        }
        if (match(buf, text12) != "unmatch")
        {
            strcpy(buff, match(buf, text12).data());
            rotationAngle2 = std::atof(buff);
        }
        if (match(buf, text13) != "unmatch")
        {
            strcpy(buff, match(buf, text13).data());
            Cmb_MotorType= std::atof(buff);
        }
        if (match(buf, text14) != "unmatch")
        {
            string s = match(buf, text14);
            string str = match_(s);
            str += ',';
            vector<double> ret;
            while (str.length())
            {
                int nextPos = str.find_first_of(',');
                string sub = str.substr(0, nextPos);
                char buff[100];
                strcpy(buff, sub.data());
                ret.push_back(atof(buff));
                str = str.substr(nextPos + 1, str.size() - nextPos);
            }
                int n = 0;
                cout << "pzChecked:";
                while (n < ret.size())
                {
                    pzChecked[n] = ret[n];//所有已指定的偏振态对应的编号存放在pzChecked数组中
                    cout << pzChecked[n] << " ";
                    n++;
                }
                pzChecked[n] = '\0';
                pzCheckedNum = n;
                cout<< endl;
        }
        if (match(buf, text15) != "unmatch")
        {
            strcpy(buff, match(buf, text15).data());
            Num_pzTimes = std::atof(buff);
        }
        if (match(buf, text16) != "unmatch")
        {
            strcpy(buff, match(buf, text16).data());
            InfiniteCycle = std::atof(buff);
        }
	    if (match(buf, text20) != "unmatch")
        {
            strcpy(cModuleFileName1, match(buf, text20).data());
            cModuleFileName1[match(buf, text20).length()] = '\0';
        }
		if (match(buf, text21) != "unmatch")
	    {
	        strcpy(cModuleFileName2, match(buf, text21).data());
	        cModuleFileName2[match(buf, text21).length()] = '\0';
	    }
		if (match(buf, text22) != "unmatch")
	    {
	        strcpy(cModuleFileName3, match(buf, text22).data());
	        cModuleFileName3[match(buf, text22).length()] = '\0';
	    }
		if (match(buf, text23) != "unmatch")
	    {
	        strcpy(cModuleFileName4, match(buf, text23).data());
	        cModuleFileName4[match(buf, text23).length()] = '\0';
	    }
		if (match(buf, text24) != "unmatch")
	    {
	        strcpy(cModuleFileName5, match(buf, text24).data());
	        cModuleFileName5[match(buf, text24).length()] = '\0';
	    }
		if (match(buf, text25) != "unmatch")
	    {
	        strcpy(cModuleFileName6, match(buf, text25).data());
	        cModuleFileName6[match(buf, text25).length()] = '\0';
	    }
    }
    infile.close();
    cout << "saveFilePath:" << saveFilePath << endl;
    cout << "resultSavePath:" << resultSavePath << endl;
    cout << "classificationResultsSavePath" << classificationResultsSavePath << endl;
    cout << "cModuleFileName1:" << cModuleFileName1 << endl;
    cout << "cModuleFileName2:" << cModuleFileName2 << endl;
    cout << "cModuleFileName3:" << cModuleFileName3 << endl;
    cout << "cModuleFileName4:" << cModuleFileName4 << endl;
    cout << "cModuleFileName5:" << cModuleFileName5 << endl;
    cout << "cModuleFileName6:" << cModuleFileName6 << endl;

    //先创建好文件夹
    char c1[100];
    sprintf(c1, "%s%d", saveFilePath, number);
    if (access(c1,00)==-1)
    {
        mkdir(c1,0777);
    }
    char c2[100];
    sprintf(c2, "%s%d", resultSavePath, number);
    if (access(c2,00)==-1)
    {
        mkdir(c2,0777);
    }
    char c3[100];
    sprintf(c3, "%s%d", classificationResultsSavePath, number);
    if (access(c3,00)==-1)
    {
        mkdir(c3,0777);
    }

    ADC_CH_SELECT = 0b00000000;//通过它来设置可用于采集的通道数
    for (int i = 0; i < CHNeedNum; i++)
    {
        if (CHNeed[i] == 1) ADC_CH_SELECT = ADC_CH_SELECT ^ 0b00000001;
        if (CHNeed[i] == 2) ADC_CH_SELECT = ADC_CH_SELECT ^ 0b00000010;
        if (CHNeed[i] == 3) ADC_CH_SELECT = ADC_CH_SELECT ^ 0b00000100;
        if (CHNeed[i] == 4) ADC_CH_SELECT = ADC_CH_SELECT ^ 0b00001000;
        if (CHNeed[i] == 5) ADC_CH_SELECT = ADC_CH_SELECT ^ 0b00010000;
        if (CHNeed[i] == 6) ADC_CH_SELECT = ADC_CH_SELECT ^ 0b00100000;
        if (CHNeed[i] == 7) ADC_CH_SELECT = ADC_CH_SELECT ^ 0b01000000;
        if (CHNeed[i] == 8) ADC_CH_SELECT = ADC_CH_SELECT ^ 0b10000000;
    }
    CH = (int)CHNeedNum;
    cout << "ADC_CH_SELECT:" << ADC_CH_SELECT << endl;
    cout << "CH:" << CH << endl;
    
    for (int i = 0; i < CHNeedNum; i++)
    {
        CHUpload[i] = CHNeed[i];
    }
    int min;
    for (int i = 0; i < CHNeedNum; i++)
    {
        min = CHUpload[i];
        for (int j = i+1; j < CHNeedNum; j++)
        {
            if (min > CHUpload[j])
            {
                min = CHUpload[j];
                CHUpload[j] = CHUpload[i];
                CHUpload[i] = min;
            }
        }
    }

    uint needSize = (uint)(Length_K * 1024L * CH * 2);
    once_size = needSize;
    const uint once_size_max = 1 * 1024 * 1024;
    once_size = once_size > once_size_max ? once_size_max : once_size;
    if (machine::Num_pzRate == 8)/////////////////////////
    {
        once_size = 50000 * 16;
    }
    once_size = (once_size - once_size % (CH * 2));
    once_data_count_small = once_size / CH / 2;//上传一次的一个通道的数据个数

    //
    countEnd = ceil((double)needSize / once_size);//总共要上传countEnd次才能达到采集长度Length_K
    amount = once_data_count_small * countEnd;//一个通道数据总个数
    
    for (int i = 0; i < CHNeedNum; i++)
    {
        if (CHNeed[i] == 1)
        {
            ch1 = new ushort[amount];
            Ch1 = new ushort[amount];
            continue;
        }
        if (CHNeed[i] == 2)
        {
            ch2 = new ushort[amount];
            Ch2 = new ushort[amount];
            continue;
        }
        if (CHNeed[i] == 3)
        {
            ch3 = new ushort[amount];
            Ch3 = new ushort[amount];
            continue;
        }
        if (CHNeed[i] == 4)
        {
            ch4 = new ushort[amount];
            Ch4 = new ushort[amount];
            continue;
        }
        if (CHNeed[i] == 5)
        {
            ch5 = new ushort[amount];
            Ch5 = new ushort[amount];
            continue;
        }
        if (CHNeed[i] == 6)
        {
            ch6 = new ushort[amount];
            Ch6 = new ushort[amount];
            continue;
        }
        if (CHNeed[i] == 7)
        {
            ch7 = new ushort[amount];
            Ch7 = new ushort[amount];
            continue;
        }
        if (CHNeed[i] == 8)
        {
            ch8 = new ushort[amount];
            Ch8 = new ushort[amount];
            continue;
        }
    }

    PolarizaV2::Setpara();
    chan = new unsigned short[amount * PolarizaV2::channum];
    PolarizaV2::amount = amount;
    PolarizaV2::Init();

    return true;
}

string machine::match(char c[], char d[])
{
    string text = c;
    char text2[50];
	sprintf(text2, "%s%s", d, "=(.*)");
	//cout<<(string)text2<<endl;
    regex pattern(text2);
    smatch results;
    auto it = results.begin();
    if (regex_match(text, results, pattern))
    {
        for (it = results.begin(); it != results.end(); ++it)
        {
            ////cout << (*it).str() << endl;
        }

        return *(--it);
    }
    else
    {
    	//cout<<"unmatch"<<endl;
        return "unmatch";
    }
}

string machine::match_(string s)
{
    regex pattern("\\{(.*)\\}");
    smatch results;
    auto it = results.begin();
    if (regex_match(s, results, pattern))
    {
        for (it = results.begin(); it != results.end(); ++it)
        {
            //cout << (*it).str() << endl;
        }
        return *(--it);
    }
}

bool machine::Open()
{
    int ret;
    try
    {
        if (!regClient)
        {
            regClient = shared_ptr<RegClient>(new RegClient());
            //regClient = new RegClient();
        }
        machine::regClient->on_rs485_recv = GetAngleEvent;
        if (!streamClient)
        {
            streamClient = shared_ptr<StreamClient>(new StreamClient());
            //streamClient = new StreamClient();
        }

        //Connect
        regConnected = false;
	std::this_thread::sleep_for(std::chrono::microseconds(50));
        ret = regClient->Connect(REMOTE_IP, REMOTE_PORT_REG, 1000);
        if (ret != 0)
        {
            cout << "ret2" << ret << endl;
            cout << "fail connect regClient" << endl;
            return false;
        }
        regConnected = true;

        //
        streamConnected = false;
	std::this_thread::sleep_for(std::chrono::microseconds(50));
        ret = streamClient->Connect(REMOTE_IP, REMOTE_PORT_STREAM, 1000);
        if (ret != 0)
        {
            cout << "ret4" << ret << endl;
            cout << "fail connect streamClient" << endl;
            return false;
        }
        streamConnected = true;

        //cout<<"connect"<<endl;
        //
        //uint data = ReadPLReg(REG_PL_SD_STATUS);
        //SdCardTotalSector = ((data >> 8) + 1) * 1024;

        //PWM
        for (uint i = 0; i < 8; i++)
        {
            std::this_thread::sleep_for(std::chrono::microseconds(500));
            ret = PWM_Set(i, 1000, 100 * (i + 1));
            if (ret != 0)
            {
                //Log("PWM_Set Error : {0}-{1}", i, ret);
                return false;
            }
        }
        //RS232
        std::this_thread::sleep_for(std::chrono::microseconds(500));
        ret = RS232_SetBauds(115200);
        if (ret != 0)
        {
            //Log("RS232_SetBauds Error : {0}", ret);
            return false;
        }
        //RS485
        std::this_thread::sleep_for(std::chrono::microseconds(500));
        ret = RS485_SetBauds(115200);
        if (ret != 0)
        {
            //Log("RS485_SetBauds Error : {0}", ret);
            return false;
        }
        //Log("�򿪳ɹ�");

        //光源初始设置
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        m_Btn_DAC_W();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        m_Btn_PWM_W0();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        ////电机初始设置
        if (setCurrentPositonAsZero == 1)m_Btn_setZero();
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
        if (setCurrentPositonAsZero2 == 1)m_Btn_setZero2();
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
        if (returnToZero == 1)m_Btn_returnZero();
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
        if (returnToZero2 == 1)m_Btn_returnZero2();
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
        m_Btn_setRotationangle();
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
        m_Btn_setRotationangle2();
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));

        ////获取当前光功率
        int ls = -1;
        for (int i = 0; i < 10; i++)
        {
            ls = m_Btn_DAC_R();
        }
        cout << "light intensity:" << ls << endl;
        //获取当前电机角度
        string id1 = "01";
        string id2 = "02";
        u32 commandCode = 0x2F;
        unsigned char data1[7];
        unsigned char data2[7];
        crc::get_angle_crc(data1, id1);
        crc::get_angle_crc(data2, id2);

        RS485_SetTxMode(false);

        RS485_SetRecvEvent(id1, commandCode);
        RS485_SenBytes(data1, 7);

        std::this_thread::sleep_for(std::chrono::milliseconds(3000));

        RS485_SetRecvEvent(id2, commandCode);
        RS485_SenBytes(data2, 7);
//
//        float x = 10;
//        cout<< "current angle1 Is:" << rotationAngle << "  " << "step is:" << x <<endl;
//        cout<< "current angle2 Is:" << rotationAngle2 << "  " << "step is:" << x <<endl;
//        while(true)
//        {
//        	switch(getchar())
//        	{
//        	case 'a': rotationAngle = rotationAngle + x; m_Btn_setRotationangle();break;
//        	case 'b': rotationAngle2 = rotationAngle2 + x; m_Btn_setRotationangle2();break;
//        	case 'c': x=1;break;
//        	case 'd': x=0.1;break;
//        	case 's': x=-1;break;
//        	case 'i': scanf("%f",&x);break;
//        	default: cout<< "current angle1 Is:" << rotationAngle << "  " << "step is:" << x <<endl;
//        			cout<< "current angle2 Is:" << rotationAngle2 << "  " << "step is:" << x <<endl;
//        	}
//        }

        return true;
    }
    catch (const int& e)
    {
        cout << "open_e" << endl;
        return false;
    }
    catch (Poco::IOException)
    {
        cout << "open_e1" << endl;
        return false;
    }
}

inline bool machine::DataGettingReady()
{
    //Start getting data
    int ret;
    try
    {
        ////�������ʡ�������ʽ
       //uint Num_pzRate = 6;
        //uint Num_pzMode = 1;
        uint rate = Num_pzRate + 2;
        //uint mode = Num_pzMode + 2;
        uint mode = 2;//�̶�Ϊͨ��tcpЭ���ϴ����ݣ��ɼ����ϵ�microSD��δ�á�
        //uint MODE_SD_WR = mode & 0x1;
        uint MODE_DDR3_UP = (mode >> 1) & 0x1;
        //�Զ��ϴ�����
        recv_busy = false;
        recv_n = 0;
        //ADC_SetRate 
        uint adc_rate = Num_pzRate + 3;
        ret = ADC_SetRate(adc_rate);
        if (ret != 0)
        {
            //Log("ADC_SetRate Error:{0}", ret);
            return false;
        }

        //ADC_Start
        Offset_K = 0;//����

        //cout << "ADC_Start" << endl;
        ret = ADC_Start(mode, Offset_K, Length_K, machine::On_Recv_Eventpz, once_size);//有参数此函数未用到
        if (ret != 0)
        {
            return false;
        }
        return true;
    }
    catch (Poco::IOException)
    {
        //Documentation("���ݲɼ�����ֹͣ��" + DateTime.Now.ToString("yyyyMMddHHmmss"));
        //Log(ex.StackTrace);
    }
}

bool machine::On_Recv_Eventpz(char* ptr, int size)
{
    Is_On_Recv_Stop = true;
    Is_Have_Data = true;
    if (countBegin < countEnd)
    {
        recv_data = (ushort*)ptr;
        GetEightChannelDataArray(recv_data);
        countBegin++;
    }
    Is_On_Recv_Stop = false;
    return Is_On_Recv_Stop;
}

bool machine::IsCycle()
{
    //采集策略
    bool status = false;
    switch (machine::InfiniteCycle)
    {
    case 0:
        status = Case1();
        break;
    case 1:
        Case2();
        break;
    case 2:
        Case3();
        break;
    }
    return status;
}

bool machine::Case1()
{
    for (int n = 0; n < pzCheckedNum; n++)
    {
        pzInformationTransformation(pzChecked[n]);
        if (pzChecked[n] != 0)
        {
            MotorTwoRun(pzITangle1, pzITangle2);
        }

        double start = clock();
        double end = clock();

        for (int i = 1; i <= Num_pzTimes; i++)
        {
            //获取当前时间
            time_t now = time(0);
            tm* ltm = localtime(&now);
            sprintf(time_save, "%d_%d_%d_%d_%d_%d_%d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday, ltm->tm_hour, ltm->tm_min, ltm->tm_sec, i);
            strategy();

            end =clock();
            //cout<< "time-strategy():" << (end - start) / CLOCKS_PER_SEC << endl;
        }
        if (Num_pzMode == 0 || Num_pzMode == 2)
        {
            char path[200];
            //获取当前时间
            time_t now = time(0);
            tm* ltm = localtime(&now);
            sprintf(time_compute, "%d_%d_%d_%d_%d_%d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday, ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
            char pzName[25];
            strcpy(pzName, pzITname.data());
            sprintf(path, "%s%d/%s_%s_IQVU-Flu.txt", resultSavePath, number, pzName, time_compute);
            //cout << "path:" << path << endl;
            PolarizaV2::Ipath1 = path;
            PolarizaV2::Writeexcel();
            PolarizaV2::clear();
        }

    }

    return true;
}

void machine::Case2()
{
	while(true)
	{
	    for (int n = 0; n < pzCheckedNum; n++)
	    {
	        pzInformationTransformation(pzChecked[n]);
	        if (pzChecked[n] != 0)
	        {
	            MotorTwoRun(pzITangle1, pzITangle2);
	        }

	        double start = clock();
	        double end = clock();

	        for (int i = 1; i <= Num_pzTimes; i++)
	        {
	            //获取当前时间
	            time_t now = time(0);
	            tm* ltm = localtime(&now);
	            sprintf(time_save, "%d_%d_%d_%d_%d_%d_%d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday, ltm->tm_hour, ltm->tm_min, ltm->tm_sec, i);
	            strategy();

	            end =clock();
	            //cout<< "time-strategy():" << (end - start) / CLOCKS_PER_SEC << endl;
	        }
	        if (Num_pzMode == 0 || Num_pzMode == 2)
	        {
	            char path[200];
	            //获取当前时间
	            time_t now = time(0);
	            tm* ltm = localtime(&now);
	            sprintf(time_compute, "%d_%d_%d_%d_%d_%d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday, ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
	            char pzName[25];
	            strcpy(pzName, pzITname.data());
	            sprintf(path, "%s%d/%s_%s_IQVU-Flu.txt", resultSavePath, number, pzName, time_compute);
	            //cout << "path:" << path << endl;
	            PolarizaV2::Ipath1 = path;
	            PolarizaV2::Writeexcel();
	            PolarizaV2::clear();
	        }
	    }
	}
}

void machine::Case3()
{
    while (true)
    {
        for (int n = 0; n < pzCheckedNum; n++)
        {
            pzInformationTransformation(pzChecked[n]);
            if (pzChecked[n] != 0)
            {
                MotorTwoRun(pzITangle1, pzITangle2);
            }

            for (int i = 1; i <= Num_pzTimes; i++)
            {
                //获取当前时间
                time_t now = time(0);
                tm* ltm = localtime(&now);
                sprintf(time_save, "%d_%d_%d_%d_%d_%d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday, ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
                times = i;
                strategy();
            }
            char path[200];
            //获取当前时间
            time_t now = time(0);
            tm* ltm = localtime(&now);
            sprintf(time_compute, "%d_%d_%d_%d_%d_%d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday, ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
            char pzName[25];
            strcpy(pzName, pzITname.data());
            sprintf(path, "%s%d/%s_%s_IQVU-Flu.txt", resultSavePath, number, pzName, time_compute);
            //cout << "path:" << path << endl;
            PolarizaV2::Ipath1 = path;
            PolarizaV2::Writeexcel();
            PolarizaV2::clear();

            char* cModuleFileName = nullptr;
            switch(pzChecked[n])
            {
            case 1:
            	cModuleFileName = cModuleFileName1;
            	break;
            case 2:
            	cModuleFileName = cModuleFileName2;
            	break;
            case 3:
            	cModuleFileName = cModuleFileName3;
            	break;
            case 4:
            	cModuleFileName = cModuleFileName4;
            	break;
            case 5:
            	cModuleFileName = cModuleFileName5;
            	break;
            case 6:
            	cModuleFileName = cModuleFileName6;
            	break;
            }
            //cout<<"here"<<endl;
	    //cout<<cModuleFileName<<endl;
            //call python api
            PyObject* po = NULL;
            PyObject* pFunc = NULL;
            PyRun_SimpleString("import sys");
            PyRun_SimpleString("sys.path.append('./')");
            PyRun_SimpleString("import joblib");
            po = PyImport_ImportModule("py_main");
            if (po == NULL)
            {
                cout << "Not found." << endl;
            }
            pFunc = PyObject_GetAttrString(po, "func");
            const char* Path = path;
            //cout<<"here1"<<endl;
            PyObject* args = Py_BuildValue("ss", Path, cModuleFileName);
            PyObject* pRet = PyObject_CallObject(pFunc, args);//返回藻类、微塑料、泥沙、其它物体共4类的占比
            int res1 = 0, res2 = 0, res3 = 0, res4 = 0;
            //cout<<"here2"<<endl;
            float res1_ratio = 0, res2_ratio = 0, res3_ratio = 0, res4_ratio = 0;
            PyArg_Parse(pRet, "(iiiiffff)", &res1, &res2, &res3, &res4, &res1_ratio, &res2_ratio, &res3_ratio, &res4_ratio);
            //cout << "ret:" << res1 << " " << res2 << " " << res3 << " " << res4 << endl;
            //cout << res1_ratio << " " << res2_ratio << " " << res3_ratio << " " << res4_ratio << endl;
            //save the results
            char path2[200];
            sprintf(path2, "%s%d/classificationResults.txt",classificationResultsSavePath, number);
        	ofstream fout(path2, ios::app);
        	fout<< res1 << " " << res2 << " " << res3 << " " << res4 << " ";
        	fout<< res1_ratio << " " << res2_ratio << " " << res3_ratio << " " << res4_ratio << "\n";
        	fout << flush; fout.close();

            //upload res


        }
    }
}

void machine::strategy()
{
	double start1 = 0, start2 = 0, start3 = 0, start4 = 0;
	double end1 = 0, end2 = 0, end3 = 0, end4 = 0;

    while (!Is_Once_recv_Finished);

    Is_Once_recv_Finished = false;

    if (Num_pzMode == 0)
    {
        Is_smallerOnce_Save_finished = false;
        Is_smallerOnce_Compute_finished = false;
        start1 = clock();
        //std::thread t1(&machine::SaveThread);
        //t1.detach();
        SaveThread();
        end1 = clock();
        start2 = clock();
        Compute();
        end2 = clock();
    }
    //���ϴ����б���
    if (Num_pzMode == 1)
    {
        Is_smallerOnce_Save_finished = false;
        start3 = clock();
        SaveThread();
        end3 = clock();
    }
    //������
    if (Num_pzMode == 2)
    {
        Is_smallerOnce_Compute_finished = false;
        start4 = clock();
        Compute();
        end4 = clock();
    }
    while ((Num_pzMode == 0) && ((!Is_smallerOnce_Save_finished) || (!Is_smallerOnce_Compute_finished)));
    while ((Num_pzMode == 1) && (!Is_smallerOnce_Save_finished));
    while ((Num_pzMode == 2) && (!Is_smallerOnce_Compute_finished));

    //if(Num_pzMode == 0)	cout<< "time-Save():" << (end1 - start1) / CLOCKS_PER_SEC << endl;
	//if(Num_pzMode == 0) cout<< "time-Compute():" << (end2 - start2) / CLOCKS_PER_SEC << endl;
	//if(Num_pzMode == 1) cout<< "time-Save():" << (end3 - start3) / CLOCKS_PER_SEC << endl;
	//if(Num_pzMode == 2) cout<< "time-Compute():" << (end4 - start4) / CLOCKS_PER_SEC << endl;
}

void machine::GetEightChannelDataArray(ushort* recv_data)
{
    for (int ii = 0; ii < once_data_count_small; ii++)
    {
        //共(countEnd-1)次从尾部追加数据
        for (int i = 0; i < CHNeedNum; i++)
        {
            if (CHNeed[i] == 1)
            {
                int j;
                for (j = 0; j < CHNeedNum; j++)
                {
                    if (CHUpload[j] == 1) break;
                }
                ch1[ii + once_data_count_small * countBegin] = recv_data[ii * CH + j];
                continue;
            }
            if (CHNeed[i] == 2)
            {
                int j;
                for (j = 0; j < CHNeedNum; j++)
                {
                    if (CHUpload[j] == 2) break;
                }
                ch2[ii + once_data_count_small * countBegin] = recv_data[ii * CH + j];
                continue;
            }
            if (CHNeed[i] == 3)
            {
                int j;
                for (j = 0; j < CHNeedNum; j++)
                {
                    if (CHUpload[j] == 3) break;
                }
                ch3[ii + once_data_count_small * countBegin] = recv_data[ii * CH + j];
                continue;
            }
            if (CHNeed[i] == 4)
            {
                int j;
                for (j = 0; j < CHNeedNum; j++)
                {
                    if (CHUpload[j] == 4) break;
                }
                ch4[ii + once_data_count_small * countBegin] = recv_data[ii * CH + j];
                continue;
            }
            if (CHNeed[i] == 5)
            {
                int j;
                for (j = 0; j < CHNeedNum; j++)
                {
                    if (CHUpload[j] == 5) break;
                }
                ch5[ii + once_data_count_small * countBegin] = recv_data[ii * CH + j];
                continue;
            }
            if (CHNeed[i] == 6)
            {
                int j;
                for (j = 0; j < CHNeedNum; j++)
                {
                    if (CHUpload[j] == 6) break;
                }
                ch6[ii + once_data_count_small * countBegin] = recv_data[ii * CH + j];
                continue;
            }
            if (CHNeed[i] == 7)
            {
                int j;
                for (j = 0; j < CHNeedNum; j++)
                {
                    if (CHUpload[j] == 7) break;
                }
                ch7[ii + once_data_count_small * countBegin] = recv_data[ii * CH + j];
                continue;
            }
            if (CHNeed[i] == 8)
            {
                int j;
                for (j = 0; j < CHNeedNum; j++)
                {
                    if (CHUpload[j] == 8) break;
                }
                ch8[ii + once_data_count_small * countBegin] = recv_data[ii * CH + j];
                continue;
            }
        }
    }
    
    if (countBegin == countEnd - 1)
    {
        while (!Is_smallerOnce_Save_finished && !Is_smallerOnce_Compute_finished);

        for (int ii = 0; ii < amount; ii++)
        {
            for (int i = 0; i < CHNeedNum; i++)
            {
                if (CHNeed[i] == 1)Ch1[ii] = ch1[ii];
                if (CHNeed[i] == 2)Ch2[ii] = ch2[ii];
                if (CHNeed[i] == 3)Ch3[ii] = ch3[ii];
                if (CHNeed[i] == 4)Ch4[ii] = ch4[ii];
                if (CHNeed[i] == 5)Ch5[ii] = ch5[ii];
                if (CHNeed[i] == 6)Ch6[ii] = ch6[ii];
                if (CHNeed[i] == 7)Ch7[ii] = ch7[ii];
                if (CHNeed[i] == 8)Ch8[ii] = ch8[ii];
            }
        }
        Is_Once_recv_Finished = true;
        countBegin = -1;
    }
}


void machine::SaveThread()
{
    try
    {
    	char cc[200];
    	char pzName[25];
    	strcpy(pzName, pzITname.data());
    	//只能一级一级创建文件夹
    	char c1[100];
    	sprintf(c1, "%s%d/%s", saveFilePath, number, pzName);
    	if (access(c1,00)==-1)
    	{
    	    mkdir(c1,0777);
    	}
    	char c2[100];
    	sprintf(c2, "%s%d/%s/%s", saveFilePath, number, pzName, time_save);
    	if (access(c2,00)==-1)
    	{
    	    mkdir(c2,0777);
    	}
        for (int i = 0; i < CHNeedNum; i++)
        {
            if (CHNeed[i] == 1)
            {
                sprintf(cc, "%s%d/%s/%s/ch%d.bin", saveFilePath, number, pzName, time_save, i+1);//文件名中含有偏振态名称
                cout << "des:" << cc << endl;
                FILE* f1;
                f1 = fopen(cc, "ab+");
                fwrite(Ch1, 2, amount, f1);
                fclose(f1);
            }
            if (CHNeed[i] == 2)
            {
                sprintf(cc, "%s%d/%s/%s/ch%d.bin", saveFilePath, number, pzName, time_save, i+1);
                cout << "des:" << cc << endl;

                FILE* f1;
                f1 = fopen(cc, "ab");
                fwrite(Ch2, 2, amount, f1);
                fclose(f1);
            }
            if (CHNeed[i] == 3)
            {
                sprintf(cc, "%s%d/%s/%s/ch%d.bin", saveFilePath, number, pzName, time_save, i+1);
                cout << "des:" << cc << endl;

                FILE* f1;
                f1 = fopen(cc, "ab");
                fwrite(Ch3, 2, amount, f1);
                fclose(f1);
            }
            if (CHNeed[i] == 4)
            {
                sprintf(cc, "%s%d/%s/%s/ch%d.bin", saveFilePath, number, pzName, time_save, i+1);
                cout << "des:" << cc << endl;

                FILE* f1;
                f1 = fopen(cc, "ab");
                fwrite(Ch4, 2, amount, f1);
                fclose(f1);
            }
            if (CHNeed[i] == 5)
            {
                sprintf(cc, "%s%d/%s/%s/ch%d.bin", saveFilePath, number, pzName, time_save, i+1);
                cout << "des:" << cc << endl;

                FILE* f1;
                f1 = fopen(cc, "ab");
                fwrite(Ch5, 2, amount, f1);
                fclose(f1);
            }
            if (CHNeed[i] == 6)
            {
                sprintf(cc, "%s%d/%s/%s/ch%d.bin", saveFilePath, number, pzName, time_save, i+1);
                cout << "des:" << cc << endl;

                FILE* f1;
                f1 = fopen(cc, "ab");
                fwrite(Ch6, 2, amount, f1);
                fclose(f1);
            }
            if (CHNeed[i] == 7)
            {
                sprintf(cc, "%s%d/%s/%s/ch%d.bin", saveFilePath, number, pzName, time_save, i+1);
                cout << "des:" << cc << endl;

                FILE* f1;
                f1 = fopen(cc, "ab");
                fwrite(Ch7, 2, amount, f1);
                fclose(f1);
            }
            if (CHNeed[i] == 8)
            {
                sprintf(cc, "%s%d/%s/%s/ch%d.bin", saveFilePath, number, pzName, time_save, i+1);
                cout << "des:" << cc << endl;

                FILE* f1;
                f1 = fopen(cc, "ab");
                fwrite(Ch8, 2, amount, f1);
                fclose(f1);
            }
        }
    }
    catch (exception ex)
    {
        //Log(ex.ToString());
        //throw ex;
    }

    Is_smallerOnce_Save_finished = true;
}

void machine::Compute()
{
    for (int i = 0; i < PolarizaV2::channum; i++)
    {
        for (int j = 0; j < amount; j++)
        {
            if (CHNeed[i] == 1)
            {
                chan[i * amount + j] = Ch1[j];
                continue;
            }
            if (CHNeed[i] == 2)
            {
                chan[i * amount + j] = Ch2[j];
                continue;
            }
            if (CHNeed[i] == 3)
            {
                chan[i * amount + j] = Ch3[j];
                continue;
            }
            if (CHNeed[i] == 4)
            {
                chan[i * amount + j] = Ch4[j];
                continue;
            }
            if (CHNeed[i] == 5)
            {
                chan[i * amount + j] = Ch5[j];
                continue;
            }
            if (CHNeed[i] == 6)
            {
                chan[i * amount + j] = Ch6[j];
                continue;
            }
            if (CHNeed[i] == 7)
            {
                chan[i * amount + j] = Ch7[j];
                continue;
            }
            if (CHNeed[i] == 8)
            {
                chan[i * amount + j] = Ch8[j];
                continue;
            }
        }
    }
    PolarizaV2::chan = chan;
    PolarizaV2::compute();
    PolarizaV2::free_temp();

    machine::Is_smallerOnce_Compute_finished = true;
}

inline int machine::ADC_Start(uint mode, uint offset, uint length, ON_RECV_EVENT on_recv_event, uint on_recv_size)
{
    try
    {
        if (mode < 1 || mode > 3) throw (int)ERR_PARAM;

        if (ADC_Running)  throw (int)ERR_ADC_RUNNING;
        if (ADC_Busy)  throw (int)ERR_ADC_BUSY;
        ADC_Busy = true;
        //
        //MODE_SD_WR = mode & 0x1;
        MODE_DDR3_UP = (mode >> 1) & 0x1;

        //�����ϴ�4MB
        const uint total_size = on_recv_size;// 1 * 1024 * 1024;
        //const uint once_size = ADC_CH * 2048;			//1K��
        const uint once_size = total_size;
        const uint once_times = total_size / once_size;
        //const float freq_up = 1.2 * 1000000 / 1024 / once_times;
        //cout << "MODE_DDR3_UP:" << MODE_DDR3_UP << endl;
        //cout << "size_small_one:" << total_size << endl;


        //DDR3上传
        		if (MODE_DDR3_UP)
        		{
        			///PL_DDR3_UP
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePLReg(REG_PL_DDR3_UP_ADDR1, 0x30000000);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePLReg(REG_PL_DDR3_UP_ADDR2, 0x30000000 + total_size);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePLReg(REG_PL_DDR3_UP_BYTE, once_size);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePLReg(REG_PL_DDR3_UP_TIMES, once_times);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePLReg(REG_PL_DDR3_UP_TIMEOUT, (uint)(0.5 * 133333333)); //500ms

        			///PS_DDR3_UP
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePSReg(REG_PS_RD_REALTIME_RECV_CANCEL, 1);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePSReg(REG_PS_RD_REALTIME_ADDR, 0x30000000);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePSReg(REG_PS_RD_REALTIME_ADDR2, 0x30000000 + total_size);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePSReg(REG_PS_RD_REALTIME_SIZE, total_size);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePSReg(REG_PS_RD_REALTIME_ONCE, 2048);

        			///HOST
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			WritePSReg(REG_PS_RD_REALTIME_RECV_READY, 1);
        			std::this_thread::sleep_for(std::chrono::microseconds(50));
        			streamClient->RecvEventStart(total_size, on_recv_event);
        		}

        		///PL_ADC_CTRL
        		std::this_thread::sleep_for(std::chrono::microseconds(50));
        		WritePLReg(REG_PL_ADC_CTRL, (MODE_SD_WR ? PL_ADC_SD_WR_EN : 0) | (MODE_DDR3_UP ? PL_ADC_DDR3_UP_EN : 0));
        		std::this_thread::sleep_for(std::chrono::microseconds(50));
        		WritePLReg(REG_PL_ADC_CH_SELECT, ADC_CH_SELECT);
        		////std::this_thread::sleep_for(std::chrono::microseconds(50));
        		////WritePLReg(REG_PL_ADC_SAMPLE_CNT, MODE_SD_WR ? K * PerKAdcSectorN : MaxSetcorN);//sample_cnt 每个ADC采样长度所用的扇区数 (adc 采集sample_cnt个256长度块 (256x2一个扇区))


        		///PL_RUN
        		std::this_thread::sleep_for(std::chrono::microseconds(50));
        		WritePLReg(REG_PL_RUN, PL_RUN_START_1 | PL_RUN_ADC_EN | (MODE_SD_WR ? PL_RUN_SD_WR_EN : 0) | (MODE_DDR3_UP ? PL_RUN_DDR3_UP_EN : 0));
        		std::this_thread::sleep_for(std::chrono::microseconds(50));
        		WritePLReg(REG_PL_RUN, PL_RUN_START_0 | PL_RUN_ADC_EN | (MODE_SD_WR ? PL_RUN_SD_WR_EN : 0) | (MODE_DDR3_UP ? PL_RUN_DDR3_UP_EN : 0));
        	}
        	catch (const int& e)
        	{
        		ADC_Busy = false;
        		return e;
        	}

        	ADC_Running = true;
        	ADC_Busy = false;
        	return 0;
}

////inline int machine::Sdcard_Status(uint* card_size, bool* card_detect, bool* card_init_ok)
////{
////    try
////    {
////        uint data = ReadPLReg(REG_PL_SD_STATUS);
////        *card_size = (data >> 8) + 1;
////        *card_detect = ((data >> 1) & 0x1) ? false : true;
////        *card_init_ok = (data & 0x1);
////    }
////    catch (const int& e)
////    {
////        return e;
////    }
////    return 0;
////}


inline void machine::GetAngleEvent(uchar ptr, string id, uchar commandCode)
{
    //cout << "ptr[2]:" << (ushort)ptr << endl;
    if(ptr==60)
    {
        recv_string_begin = true;
    }
    if (recv_string_begin)
    {
        num_char++;
    }
    if (num_char == 6)
    {
        angle_low = (unsigned int)(ptr);
    }
    if (num_char == 7)
    {
        angle_high = (unsigned int)(ptr);

        double angle = ((double)(angle_high << 8) + (double)angle_low)
            * ((double)360 / (double)16384);
        if (id == "01")
        {
            cout << "angle1:" << angle << endl;
        }
        if (id == "02")
        {
            cout << "angle2:" << angle << endl;
        }

        recv_string_begin = false;
        num_char = 0;
    }
    //cout << "num_char:" << num_char << endl;
}

inline void machine::RS485_SetRecvEvent(string id, uchar commandCode)
{
    ////machine::regClient->on_rs485_recv = GetAngleEvent;
    machine::regClient->id = id;
    machine::regClient->commandCode = commandCode;
}


inline uint machine::ReadPLReg(uint addr)
{
    if (!regConnected) throw ERR_REG_UNCONNECTED;

    int ret = 0;
    uint data = 0;
    ret = regClient->ReadPL(addr, &data, 200);
    if (ret != 0) throw ret;

    return data;
}

inline int machine::PWM_Set(uint id, uint period, uint width)
{
    try
    {
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePLReg(REG_PWM_PERIOD + id, period);
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePLReg(REG_PWM_WIDTH + id, width);

    }
    catch (const int& e)
    {
        return e;
    }
    return 0;
}

inline void machine::WritePLReg(uint addr, uint data)
{
    if (!regConnected) throw ERR_REG_UNCONNECTED;

    int ret = 0;
    ret = regClient->WritePL(addr, data);
    if (ret != 0) throw ret;
}

inline int machine::RS232_SetBauds(uint val)
{
    try
    {
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePSReg(REG_RS232_BAUDS, val);
    }
    catch (const int& e)
    {
        return e;
    }
    return 0;
}

inline void machine::WritePSReg(uint addr, uint data)
{
    if (!regConnected) throw ERR_REG_UNCONNECTED;

    int ret = 0;
    ret = regClient->WritePS(addr, data);
    if (ret != 0) throw ret;
}

inline int machine::RS485_SetBauds(uint val)
{
    try
    {
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePSReg(REG_RS485_BAUDS, val);
    }
    catch (const int& e)
    {
        return e;
    }
    return 0;
}

inline int machine::ADC_SetRate(uint rate)
{
    int ret;
    if (rate < 3 || rate > 11) return ERR_PARAM;
    const  uint cycle_list[12] = { 60, 75, 80, 100, 120, 150, 200, 240, 300, 400, 600, 1200 };
    try
    {
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePLReg(REG_PL_ADC_CYCLE, cycle_list[rate]);
    }
    catch (const int& e)
    {
        return e;
    }
    return 0;
}


inline void machine::MotorTwoRun(double Anglepz1, double Anglepz2)
{
    unsigned char data11[11];
    unsigned char data21[11];
    unsigned char data12[18];
    unsigned char data22[18];

    if (Cmb_MotorType == 0)
    {
        crc::SetAngles(data11, "01", Anglepz1);//默认电机类型为海泰电机DM-Z
        crc::SetAngles(data21, "02", Anglepz2);//默认电机类型为海泰电机DM-Z
    }
    else
    {
        //Motorbw^ m = gcnew Motorbw();//光毓机电RMD-L系列电机
        //for (int i = 0; i < 18; i++)
        //{
        //    data12[i] = m->setRotationangle(Anglepz1, "01")[i];
        //}
        //for (int i = 0; i < 18; i++)
        //{
        //    data22[i] = m->setRotationangle(Anglepz2, "02")[i];
        //}
    }

    int ret = 0;
    ret = RS485_SetTxMode(true);//设置发送模式
    if (ret != 0)
    {
        //Log("RS485_SetTxMode Error : {0}", ret);
        return;
    }

    if (Cmb_MotorType == 0)
    {
        ret = RS485_SenBytes(data11, 11);//发送指令
    }
    else
    {
        ret = RS485_SenBytes(data12, 18);
    }

    if (ret != 0)
    {
        //Log("RS485_SenBytes Error : {0}", ret);
        return;
    }
    else
    {
        //Log("电机1位置：" + Anglepz1.ToString() + "°");
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    //Thread.Sleep(data1.Length);//延迟适当的时间,避免发送的数据被自己接收到

    if (Cmb_MotorType == 0)
    {
        ret = RS485_SenBytes(data21, 11);
    }
    else
    {
        ret = RS485_SenBytes(data22, 18);
    }
    if (ret != 0)
    {
        //Log("RS485_SenBytes Error : {0}", ret);
        return;
    }
    else
    {
        //Log("电机2位置：" + Anglepz2.ToString() + "°");
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    //////Thread.Sleep(data2.Length);//延迟适当的时间,避免发送的数据被自己接收到

}


inline int machine::RS485_SetTxMode(bool b)
{
    try
    {
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePSReg(REG_RS485_TX_STATUS, b);
    }
    catch (const int& e)
    {
        return e;
    }
    return 0;
}

inline int machine::RS485_SenBytes(uchar* data, int size)
{
    int remain = size;
    int ok = 0;
    int len;
    const int oncemax = 1024;

    int ret;
    while (remain > 0)
    {
        len = remain > oncemax ? oncemax : remain;
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        ret = regClient->WritePSStream(CMD_RS485_DAT_STREAM, (char*)(data + ok), len);
        if (ret != 0)
            return ERR_REG_WR_STREAM;
        ok += len;
        remain -= len;
    }

    return 0;
}

inline void machine::m_Btn_setZero()
{
    unsigned char data11[7];
    unsigned char data12[5];

    if (Cmb_MotorType == 0)
    {
        crc::SetZero(data11, "01");//默认电机类型为海泰电机DM-Z
    }
    else
    {
        //Motorbw^ m = gcnew Motorbw();//光毓机电RMD-L系列电机
        //for (int i = 0; i < 5; i++)
        //{
        //    data12[i] = m->setZeroposition("01")[i];
        //}
    }

    int ret = 0;
    if (Cmb_MotorType == 0)
    {
        ret = RS485_SenBytes(data11, 7);//发送指令
        if (ret != 0)cout << "ret1" << endl;
    }
    else
    {
        ret = RS485_SenBytes(data12, 5);
    }
}

inline void machine::m_Btn_setRotationangle()
{
    double angle = (double)rotationAngle;
    unsigned char data11[11];
    unsigned char data12[18];

    if (Cmb_MotorType == 0)
    {
        crc::SetAngles(data11, "01", angle);//默认电机类型为海泰电机DM-Z
    }
    else
    {
        //Motorbw^ m = gcnew Motorbw();//光毓机电RMD-L系列电机
        //for (int i = 0; i < 18; i++)
        //{
        //    data12[i] = m->setRotationangle(angle, "01")[i];
        //}
    }

    int ret = 0;
    ret = RS485_SetTxMode(true);//设置为发送状态
    if (ret != 0)
    {
        //Log("RS485_SetTxMode Error : {0}", ret);
        cout << "ret2" << endl;
        return;
    }

    if (Cmb_MotorType == 0)
    {
        ret = RS485_SenBytes(data11, 11);//发送指令
        if (ret != 0)cout << "ret3" << endl;
    }
    else
    {
        ret = RS485_SenBytes(data12, 18);
    }
}

inline void machine::m_Btn_returnZero()
{
    unsigned char data11[7];
    unsigned char data12[18];

    if (Cmb_MotorType == 0)
    {
        crc::ReturnZero(data11, "01");//默认电机类型为海泰电机DM-Z
    }
    else
    {
        //Motorbw^ m = gcnew Motorbw();//光毓机电RMD-L系列电机
        //for (int i = 0; i < 18; i++)
        //{
        //    data12[i] = m->returnZeroposition("01")[i];
        //}
    }
    int ret = 0;
    if (Cmb_MotorType == 0)
    {
        ret = RS485_SenBytes(data11, 7);//发送指令
        if (ret != 0)cout << "ret4" << endl;
    }
    else
    {
        ret = RS485_SenBytes(data12, 18);
    }
}

inline void machine::m_Btn_setZero2()
{
    unsigned char data21[7];
    unsigned char data22[5];

    if (Cmb_MotorType == 0)
    {
        crc::SetZero(data21, "02");//默认电机类型为海泰电机DM-Z
    }
    else
    {
        //Motorbw^ m = gcnew Motorbw();//光毓机电RMD-L系列电机
        //for (int i = 0; i < 5; i++)
        //{
        //    data22[i] = m->setZeroposition("02")[i];
        //}
    }

    int ret = 0;
    if (Cmb_MotorType == 0)
    {
        ret = RS485_SenBytes(data21, 7);//发送指令
        if (ret != 0)cout << "ret5" << endl;
    }
    else
    {
        ret = RS485_SenBytes(data22, 5);
    }
}

inline void machine::m_Btn_setRotationangle2()
{
    double angle = (double)rotationAngle2;
    unsigned char data21[11];
    unsigned char data22[18];

    if (Cmb_MotorType == 0)
    {
        crc::SetAngles(data21, "02", angle);//默认电机类型为海泰电机DM-Z
    }
    else
    {
        //Motorbw^ m = gcnew Motorbw();//光毓机电RMD-L系列电机
        //for (int i = 0; i < 18; i++)
        //{
        //    data22[i] = m->setRotationangle(angle, "02")[i];
        //}
    }

    int ret = 0;
    ret = RS485_SetTxMode(true);//设置为发送状态
    if (ret != 0)
    {
        //Log("RS485_SetTxMode Error : {0}", ret);
        cout << "ret6" << endl;
        return;
    }

    if (Cmb_MotorType == 0)
    {
        ret = RS485_SenBytes(data21, 11);//发送指令
        if (ret != 0)cout << "ret7" << endl;
    }
    else
    {
        ret = RS485_SenBytes(data22, 18);
    }
}

inline void machine::m_Btn_returnZero2()
{
    unsigned char data21[7];
    unsigned char data22[18];

    if (Cmb_MotorType == 0)
    {
        crc::ReturnZero(data21, "02");//默认电机类型为海泰电机DM-Z
    }
    else
    {
        //Motorbw^ m = gcnew Motorbw();//光毓机电RMD-L系列电机
        //for (int i = 0; i < 18; i++)
        //{
        //    data22[i] = m->returnZeroposition("02")[i];
        //}
    }
    int ret = 0;
    if (Cmb_MotorType == 0)
    {
        ret = RS485_SenBytes(data21, 7);//发送指令
        if (ret != 0)cout << "ret8" << endl;
    }
    else
    {
        ret = RS485_SenBytes(data22, 18);
    }
}


inline void machine::m_Btn_DAC_W()
{
    uint val = (uint)m_Num_DAC * 16;
    //Log("设置光强为：{0}mv", m_Num_DAC.Value);
    int ret = DAC_Write(val);
    if (ret != 0)
    {
        //Log("DAC_Write Error : {0}", ret);
        cout << "m_Btn_DAC_W_error" << endl;
        return;
    }
}

inline int machine::m_Btn_DAC_R()
{
    uint val = 0;
    int ret = DAC_Read(&val);//read strenth
    if (ret != 0)
    {
        //Log("DAC_Read Error : {0}", ret);
        return -1;
    }
    int m_Num_DAC = val / 16;
    return m_Num_DAC;
}

inline void machine::m_Btn_PWM_W0()
{
    PwmSet(2);
    //PwmSet(1); Thread.Sleep(20);
    //PwmSet(2);  Thread.Sleep(20);
    //PwmSet(3);   Thread.Sleep(20);
    //PwmSet(4); Thread.Sleep(20);
    //PwmSet(5); Thread.Sleep(20);
    //PwmSet(6); Thread.Sleep(20);
    //PwmSet(7); Thread.Sleep(20);
    //PwmSet(8); Thread.Sleep(20);

}

/*private void m_Btn_PWM_R0()
{

}*/

inline void machine::PwmSet(uint id)
{
    uint period = (uint)m_Num_PWM_P0 * 100000000;//周期
    uint dutyCycle = (uint)m_Num_PWM_W0;//占空比
    uint width = (uint)(dutyCycle * 0.01 * period);
    //Log("设置闪烁周期为：{0}s", m_Num_PWM_P0.Value);
    //Log("设置占空比为：{0}%", dutyCycle);
    int ret = PWM_Set(id, period, width);
    if (ret != 0)
    {
        //Log("PWM_Set[{0}] Error : {1}", id, ret);
        cout << "m_Btn_PWM_W0_error" << endl;
    }
}


inline int machine::DAC_Write(uint val)
{
    try
    {
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePLReg(REG_PL_DAC_VAL, val);
        Flash_Write();
    }
    catch (const int& e)
    {
        return e;
    }
    return 0;
}

inline int machine::DAC_Read(uint* val)
{
    try
    {
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        *val = ReadPLReg(REG_PL_DAC_VAL);
    }
    catch (const int& e)
    {
        return e;
    }
    return 0;
}

inline void machine::Flash_Write()
{
    try
    {
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePSReg(REG_FLASH_SAVE, 1);
    }
    catch (const int& e)
    {
        throw e;
    }
}

void machine::pzInformationTransformation(int checkedNum)//偏振角度、字符串信息转换
{
	if (checkedNum == 0)
	{
	    pzITname = "undef_pz";
	}
    if (checkedNum == 1)
    {
        pzITangle1 = 0;//电机1的旋转角度
        pzITangle2 = 0;//电机2的旋转角度
        pzITtype = " 0°";//偏振态类型名称
        pzITname = "0pz";//保存文件夹名称
    }
    if (checkedNum == 2)
    {
        pzITangle1 = 15;
        pzITangle2 = 30;
        pzITtype = " 30°";
        pzITname = "30pz";
    }
    if (checkedNum == 3)
    {
        pzITangle1 = 22.5;
        pzITangle2 = 45;
        pzITtype = " 45°";
        pzITname = "45pz";
    }
    if (checkedNum == 4)
    {
        pzITangle1 = 30;
        pzITangle2 = 60;
        pzITtype = " 60°";
        pzITname = "60pz";
    }
    if (checkedNum == 5)
    {
        pzITangle1 = 45;
        pzITangle2 = 90;
        pzITtype = " 90°";
        pzITname = "90pz";
    }
    if (checkedNum == 6)
    {
        pzITangle1 = 67.5;
        pzITangle2 = 45;
        pzITtype = " 135°";
        pzITname = "135pz";
    }
    if (checkedNum == 7)
    {
        pzITangle1 = 0;
        pzITangle2 = 45;
        pzITtype = "左旋";
        pzITname = "leftpz";
    }
    if (checkedNum == 8)
    {
        pzITangle1 = 0;
        pzITangle2 = 135;
        pzITtype = "右旋";
        pzITname = "rightpz";
    }
}


inline bool machine::ADC_Stop()
{
    try
    {
        ///PL_ADC_CTRL
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePLReg(REG_PL_ADC_CTRL, PL_ADC_STOP_1);
        std::this_thread::sleep_for(std::chrono::microseconds(50));
        WritePLReg(REG_PL_ADC_CTRL, PL_ADC_STOP_0);

        ///PL_SD_WR
        //if (MODE_SD_WR)
        //{
          //  std::this_thread::sleep_for(std::chrono::microseconds(50));
            //WritePLReg(REG_PL_SD_WR_STOP, PL_SD_STOP_1);
           // std::this_thread::sleep_for(std::chrono::microseconds(50));
            //WritePLReg(REG_PL_SD_WR_STOP, PL_SD_STOP_0);
        //}

        ///PL_DDR3_UP
        //if (MODE_DDR3_UP)
        //{
            std::this_thread::sleep_for(std::chrono::microseconds(50));
            WritePLReg(REG_PL_DDR3_UP_STOP, PL_SD_STOP_1);
            std::this_thread::sleep_for(std::chrono::microseconds(50));
            WritePLReg(REG_PL_DDR3_UP_STOP, PL_SD_STOP_0);

            streamClient->RecvEventStop();
            std::this_thread::sleep_for(std::chrono::microseconds(50));
            WritePSReg(REG_PS_RD_REALTIME_RECV_CANCEL, 1);
        //}

        ADC_Running = false;
    }
    catch (const int& e)
    {
        return false;
    }
    catch(...)
    {
    	return false;
    }
    return true;
}

inline void machine::Close()
{
    if (regConnected)
    {
        regConnected = false;
        regClient->Close();
    }

    if (streamConnected)
    {
        streamConnected = false;
        streamClient->Close();
    }
}

inline void machine::FreeMachine()
{
    if (Ch1 != NULL)delete[] Ch1; Ch1 = nullptr;
    if (Ch2 != NULL)delete[] Ch2; Ch2 = nullptr;
    if (Ch3 != NULL)delete[] Ch3; Ch3 = nullptr;
    if (Ch4 != NULL)delete[] Ch4; Ch4 = nullptr;
    if (Ch5 != NULL)delete[] Ch5; Ch5 = nullptr;
    if (Ch6 != NULL)delete[] Ch6; Ch6 = nullptr;
    if (Ch7 != NULL)delete[] Ch7; Ch7 = nullptr;
    if (Ch8 != NULL)delete[] Ch8; Ch8 = nullptr;

    if (chan != nullptr)delete[] chan; chan = nullptr;
    if (recv_data != NULL)delete[] recv_data; recv_data = nullptr;

    //无需手动释放！
    ///////if (initialFileName != NULL)delete initialFileName; initialFileName = nullptr;////////////

    if (cModuleFileName1 != NULL)delete[] cModuleFileName1; cModuleFileName1 = nullptr;
    if (cModuleFileName2 != NULL)delete[] cModuleFileName2; cModuleFileName2 = nullptr;
    if (cModuleFileName3 != NULL)delete[] cModuleFileName3; cModuleFileName3 = nullptr;
    if (cModuleFileName4 != NULL)delete[] cModuleFileName4; cModuleFileName4 = nullptr;
    if (cModuleFileName5 != NULL)delete[] cModuleFileName5; cModuleFileName5 = nullptr;
    if (cModuleFileName6 != NULL)delete[] cModuleFileName6; cModuleFileName6 = nullptr;

    if (saveFilePath != NULL)delete[] saveFilePath; saveFilePath = nullptr;
    if (resultSavePath != NULL)delete[] resultSavePath; resultSavePath = nullptr;

    PolarizaV2::free();
}

bool machine::ContactTest()
{
    bool status = false;
    status = machine::Open();
    status = machine::DataGettingReady();
    //数据上传测试，看是否有数据上传(数据量一致是肯定的)
    auto start = std::chrono::system_clock::now();
    while (!Is_Have_Data)
    {
        //超时
        auto end = std::chrono::system_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        if (duration.count() > 20000)return false;
    }
    status = machine::ADC_Stop();
    machine::Close();

    ADC_Running = false;
    ADC_Busy = false;
    regConnected = false;
    streamConnected = false;
    Sdcard_Read_Busy = false;
    Is_Have_Data = false;
    Is_On_Recv_Stop = false;
    Is_Once_recv_Finished = false;
    Is_smallerOnce_Save_finished = true;
    Is_smallerOnce_Compute_finished = true;

    return true;
}

bool machine::OFF_ON()
{
    bool status = false;
    //继电器通断
    int fd, ret;
    /* 打开设备 */
    fd = open("/dev/led", O_RDWR);
    if(0 > fd)
    {
	printf("file /dev/led open failed!\r\n");
	return -1;
    }
    /* close */
    unsigned char buf = 0;
    ret = write(fd, &buf, 1);
    if(0 > ret)
    {
	printf("Close LED Failed!\r\n");
	close(fd);
	return -1;
    }
    std::this_thread::sleep_for(std::chrono::seconds(5));//断开5秒后接通
    /* open */
    buf = 1;
    ret = write(fd, &buf, 1);
    if(0 > ret)
    {
	printf("Open LED Failed!\r\n");
	close(fd);
	return -1;
    }
    /* 关闭设备 */
    close(fd);
    std::this_thread::sleep_for(std::chrono::seconds(10));//接通后等待10秒
    
    return true;
}

