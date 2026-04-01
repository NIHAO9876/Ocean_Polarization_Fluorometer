#pragma once
#ifndef _CONFIG_H_
#define _CONFIG_H_
#include<string>
struct parameter
{
	//已在polarizaV2中从配置文件中读取
	////int channum = 5;//文件中数据个数
	////int SamplingRate = 200000;//采样率
	////double Cut_off_frequency = 20000;//截止频率
	////double	Signal_to_noise_ratio = 5; //信噪比
	////int Pulse_interval = 5; //2个脉冲之间的最短时间间隔，单位ms
	////float Pulse_duration = 0.05; //最小的脉冲持续时间，单位ms
	////double Maximum = 60000;
	////int num = 0;//几个文件
	



	double B[3] = { 2.413590490419615e-04,4.827180980839230e-04,2.413590490419615e-04 };
	int Bnum = 3;//B数组大小
	double A[3] = { 1,-1.955578240315036,0.956543676511203 };
	int Anum = 3;//A数组大小
	double M[16] = { 25783.2691147305, -4780.23977401629, -1191.50436817933,24936.2079862065,
18783.2230925088,18731.8897182501,-523.949337342923,-283.856911456896,
20039.9367119472,-14132.4262968868,13197.0730183924,5651.88320259962,
17949.6722947765, -12453.8632920248, -11279.6771818403, -6438.74556068988 };
	int Mnum = 4;//M数组宽


	std::string path = "D:\\程序\\zz程序\\最近工作\\dll整理\\熊志航\\张-岑";//文件夹路径
	std::string iquv5path = "IQVU-Flu.txt";//保存路径
	//std::string F1path = "F1.xlsx";
};
#endif