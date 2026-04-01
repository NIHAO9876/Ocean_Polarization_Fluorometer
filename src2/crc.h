#pragma once
#include<iostream>
#include <vector>

using namespace std;

class crc
{
public:
    static unsigned char HexStrToByte(string hex)
    {
        //int bytelen = hex.length() / 2;
        string strByte;
        unsigned int ui;
        unsigned char by;
        //for (int i = 0; i < bytelen; i++)
        //{
        strByte = hex.substr(0 * 2, 2);
        sscanf(strByte.c_str(), "%x", &ui);
        by = ui;
        //}
        return by;
    }

    static void ushortToBytes(unsigned char bytes[], unsigned short i, int size = 2)
    {
        memset(bytes, 0, sizeof(unsigned char) * size);
        bytes[0] = (unsigned char)(0xff & i);
        bytes[1] = (unsigned char)((0xff00 & i) >> 8);
        //bytes[2] = (unsigned char)((0xff0000 & i) >> 16);
        //bytes[3] = (unsigned char)((0xff000000 & i) >> 24);
    }

public:
    static unsigned short CRC16(unsigned char bytes[], int n)
    {
        unsigned short value;
        unsigned short newLoad = 0xffff, In_value;
        int count = 0;
        for (int i = 0; i < n; i++)
        {

            value = (unsigned short)bytes[i];

            newLoad = (unsigned short)((int)value ^ (int)newLoad);
            
            In_value = 0xA001;

            while (count < 8)
            {

                if ((int)newLoad % 2 == 1)//判断最低位是否为1
                {
                    newLoad -= 0x00001;
                    newLoad = (unsigned short)((int)newLoad / 2);//右移一位
                    count++;//计数器加一
                    newLoad = (unsigned short)((int)newLoad ^ (int)In_value);//异或操作
                }
                else
                {
                    newLoad = (unsigned short)((int)newLoad / 2);//右移一位
                    count++;//计数器加一
                }
            }
            count = 0;
        }

        return newLoad;

    }

    static void get_angle_crc(unsigned char b[], string id)//id：设备id；获取归零置零byte数组
    {
        string split[] = { "3E", "00", id, "2F", "00" };//初始数组
        vector<unsigned char> data;//数据列表
        for (int i = 0; i < sizeof(split) / sizeof(split[0]); i++)//把初始数组储存在数据列表
        {
            data.push_back(HexStrToByte(split[i]));
        }
        //unsigned short a = CRC16(data.ToArray());
        unsigned char Data[5];
        for (int i = 0; i < data.size(); i++)
        {
            Data[i] = data[i];
        }
        unsigned char b2[2];
        ushortToBytes(b2, CRC16(Data, 5));//获取校验码并转成byte数组
        for (int i = 0; i < 2; i++)
        {
            data.push_back(b2[i]);//将校验数组加入数据列表末尾
        }
        for (int i = 0; i < data.size(); i++)
        {
            b[i] = data[i];
        }
    }

    static void ReturnZero(unsigned char b[], string id)//id：设备id；获取归零置零byte数组
    {
        string split[] = { "3E", "00", id, "52", "00" };//初始数组
        vector<unsigned char> data;//数据列表
        for (int i = 0; i < sizeof(split) / sizeof(split[0]); i++)//把初始数组储存在数据列表
        {
            data.push_back(HexStrToByte(split[i]));
        }
        //unsigned short a = CRC16(data.ToArray());
        unsigned char Data[5];
        for (int i = 0; i < data.size(); i++)
        {
            Data[i] = data[i];
        }
        unsigned char b2[2];
        ushortToBytes(b2, CRC16(Data, 5));//获取校验码并转成byte数组
        for (int i = 0; i < 2; i++)
        {
            data.push_back(b2[i]);//将校验数组加入数据列表末尾
        }
        for (int i = 0; i < data.size(); i++)
        {
            b[i] = data[i];
        }
    }

    static void SetZero(unsigned char b[], string id)//id：设备id；获取归零置零byte数组
    {

        string split[] = { "3E", "00", id, "21", "00" };//初始数组
        vector<unsigned char> data;//数据列表
        for (int i = 0; i < sizeof(split) / sizeof(split[0]); i++)//把初始数组储存在数据列表
        {
            data.push_back(HexStrToByte(split[i]));
        }
        //ushort a = CRC16(data.ToArray());
        unsigned char Data[5];
        for (int i = 0; i < data.size(); i++)
        {
            Data[i] = data[i];
        }
        unsigned char b2[2];
        ushortToBytes(b2, CRC16(Data, 5));//获取校验码并转成byte数组
        for (int i = 0; i < 2; i++)
        {
            data.push_back(b2[i]);//将校验数组加入数据列表末尾
        }
        for (int i = 0; i < data.size(); i++)
        {
            b[i] = data[i];
        }
    }
    static void SetAngles(unsigned char b[], string id, double Angles)//id：设备id；获取归零置零byte数组
    {

        string split[] = { "3E", "00", id, "55", "04" };//初始数组
        int AnglesD = (int)(Angles / 360 * 16384);
        unsigned char* angles = new unsigned char[4];
        angles[3] = (unsigned char)((AnglesD >> 24) & 0xFF);
        angles[2] = (unsigned char)((AnglesD >> 16) & 0xFF);
        angles[1] = (unsigned char)((AnglesD >> 8) & 0xFF);
        angles[0] = (unsigned char)(AnglesD & 0xFF);
        vector<unsigned char> data;//数据列表
        for (int i = 0; i < sizeof(split) / sizeof(split[0]); i++)//把初始数组储存在数据列表
        {
            data.push_back(HexStrToByte(split[i]));
        }

        //ushort a = CRC16(data.ToArray());
        for (int i = 0; i < 4; i++)
        {
            data.push_back(angles[i]);
        }
        unsigned char Data[9];
        for (int i = 0; i < data.size(); i++)
        {
            Data[i] = data[i];
        }
        unsigned char b2[2];
        ushortToBytes(b2, CRC16(Data, 9));//获取校验码并转成byte数组
        for (int i = 0; i < 2; i++)
        {
            data.push_back(b2[i]);//将校验数组加入数据列表末尾
        }
        for (int i = 0; i < data.size(); i++)
        {
            b[i] = data[i];
        }
    }
};