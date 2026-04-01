#pragma once
#ifndef _POLARIZATION_H_
#define _POLARIZATION_H_
#endif
#include"config.h"
#include"common.h"

#include "pch.h"
#include"FiltFiltM.h"
#include"ShowQUV.h"

#include<stdio.h>
#include<stdlib.h>
#include<iostream>
#include<fstream>

#include "M_FP.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

class PolarizaV2
{
public:
	PolarizaV2();
	~PolarizaV2();
	static int Setpara();
	static int Writeexcel();

	static int Init();
	static int compute();
	static void free_temp();
	static int clear();
	static int free();
	static int Getl1size()
	{
		return L1.size();
	}
	static string match(char c[], char d[]);
	static string match_(string s);

public:
	static const char* initialFileName;
	static int channum;//�ļ������ݸ���
	static int SamplingRate;//������
	static double Cut_off_frequency;//��ֹƵ��
	static double	Signal_to_noise_ratio; //�����
	static int Pulse_interval; //2������֮������ʱ��������λms
	static float Pulse_duration; //��С���������ʱ�䣬��λms
	static double Maximum;
	static int num;//�����ļ�
	static double* B;
	static double* A;
	static double* M;
	static string path1;//�ļ�·��
	static int amount;//�ɼ�����
	static unsigned short* chan;//������

	static double* data;
	static double* Ft_L;
	static vector<double>L1;
	static vector<double>P1;
	static vector<double>M1;
	static vector<double>H1;
	static vector<double>F1;
	static vector<int>locs;
	static vector<string> files;

	static string Ipath1;
	static string F1path1;
	static double* Stokess;

	static int countBegin;
};

PolarizaV2::PolarizaV2()
{

}

PolarizaV2::~PolarizaV2()
{

}

const char* PolarizaV2::initialFileName;
int PolarizaV2::channum;//�ļ������ݸ���
int PolarizaV2::SamplingRate;//������
double PolarizaV2::Cut_off_frequency;//��ֹƵ��
double PolarizaV2::Signal_to_noise_ratio; //�����
int PolarizaV2::Pulse_interval; //2������֮������ʱ��������λms
float PolarizaV2::Pulse_duration; //��С���������ʱ�䣬��λms
double PolarizaV2::Maximum;
int PolarizaV2::num;//�����ļ�
double* PolarizaV2::B;
double* PolarizaV2::A;
double* PolarizaV2::M;
string PolarizaV2::path1;//�ļ�·��
int PolarizaV2::amount;//�ɼ�����
unsigned short* PolarizaV2::chan;//������

double* PolarizaV2::data;
double* PolarizaV2::Ft_L;
vector<double> PolarizaV2::L1;
vector<double> PolarizaV2::P1;
vector<double> PolarizaV2::M1;
vector<double> PolarizaV2::H1;
vector<double> PolarizaV2::F1;
vector<int> PolarizaV2::locs;
vector<string> PolarizaV2::files;

string PolarizaV2::Ipath1;
string PolarizaV2::F1path1;
double* PolarizaV2::Stokess;

int PolarizaV2::countBegin = 0;

int PolarizaV2::Setpara()
{
	//const char* initialFileName;
	//initialFileName = "C:\\Users\\lxg\\Documents\\Myfiles\\1x8\\InitialSettings_ComputeModule.txt";
	//cout << initialFileName << endl;

	ifstream infile;
	infile.open(initialFileName, ios::in);
	if (!infile.is_open())
	{
		cout << "文件打开失败" << endl;
		return 0;
	}
	char buf[1024];
	int i = 1;
	float BUF1[20] = { 0 };
	int length;
	float res;
	double B1[50];//B数组大小
	int Bnum;
	double A1[50];//A数组大小
	int Anum;
	double M1[100];
	int Mnum;//M数组宽
	
	char text1[] = "channum";
	char text2[] = "SamplingRate";
	char text3[] = "Cut_off_frequency";
	char text4[] = "Signal_to_noise_ratio";
	char text5[] = "Pulse_interval";
	char text6[] = "Pulse_duration";
	char text7[] = "Maximum";
	char text8[] = "num";
	char text9[] = "Bnum";
	char text10[] = "Anum";
	char text11[] = "Mnum";
	char text12[] = "B";
	char text13[] = "A";
	char text14[] = "M";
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
		if (match(buf, text1) != "unmatch")
		{
			strcpy(buff, match(buf, text1).data());
			channum = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text2) != "unmatch")
		{
			strcpy(buff, match(buf, text2).data());
			SamplingRate = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text3) != "unmatch")
		{
			strcpy(buff, match(buf, text3).data());
			Cut_off_frequency = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text4) != "unmatch")
		{
			strcpy(buff, match(buf, text4).data());
			Signal_to_noise_ratio = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text5) != "unmatch")
		{
			strcpy(buff, match(buf, text5).data());
			Pulse_interval = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text6) != "unmatch")
		{
			strcpy(buff, match(buf, text6).data());
			Pulse_duration = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text7) != "unmatch")
		{
			strcpy(buff, match(buf, text7).data());
			Maximum = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text8) != "unmatch")
		{
			strcpy(buff, match(buf, text8).data());
			num = std::atof(buff);
			//cout << "match!" << endl;
		}

		if (match(buf, text9) != "unmatch")
		{
			strcpy(buff, match(buf, text9).data());
			Bnum = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text10) != "unmatch")
		{
			strcpy(buff, match(buf, text10).data());
			Anum = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text11) != "unmatch")
		{
			strcpy(buff, match(buf, text11).data());
			Mnum = std::atof(buff);
			//cout << "match!" << endl;
		}
		if (match(buf, text12) != "unmatch")
		{
			string s = match(buf, text12);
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
			while (n < ret.size())
			{
				B1[n] = ret[n];
				//cout << "B1:" << B1[n] << endl;
				n++;
			}
			B1[n] = '\0';
			//cout << "match!" << endl;
		}
		if (match(buf, text13) != "unmatch")
		{
			string s = match(buf, text13);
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
			while (n < ret.size())
			{
				A1[n] = ret[n];
				//cout << "A1:" << A1[n] << endl;
				n++;
			}
			A1[n] = '\0';
			//cout << "match!" << endl;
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
			while (n < ret.size())
			{
				M1[n] = ret[n];
				//cout << "M1:" << M1[n] << endl;
				n++;
			}
			M1[n] = '\0';
			//cout << "match!" << endl;
		}
	}

	//channum = BUF1[0];//文件中数据个数
	//SamplingRate = BUF1[1];//采样率
	//Cut_off_frequency = BUF1[2];//截止频率
	//Signal_to_noise_ratio = BUF1[3];//信噪比
	//Pulse_interval = BUF1[4];//2个脉冲之间的最短时间间隔，单位ms
	//Pulse_duration = BUF1[5];//最小的脉冲持续时间，单位ms
	//Maximum = BUF1[6];
	//num = BUF1[7];//计算一次采集长度，num=1


	//parameter Pt;
	
	B = new double[Bnum]();
	A = new double[Anum]();
	M = new double[Mnum * Mnum]();
	memcpy(B, B1, sizeof(double) * Bnum);
	memcpy(A, A1, sizeof(double) * Anum);
	memcpy(M, M1, sizeof(double) * Mnum * Mnum);
	////path1 = Pt.path;
	////Ipath1 = Pt.iquv5path;//����������·��
	//F1path1 = Pt.F1path;

	return 0;
}

string PolarizaV2::match(char c[], char d[])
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
		return "unmatch";
	}
}

string PolarizaV2::match_(string s)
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

int PolarizaV2::Init()
{
	data = new double[amount]();
	Ft_L = new double[amount]();
	return 0;
}

int PolarizaV2::compute()
{

	for (size_t N = 0; N < num; N++)
	{

		for (int i = 0; i < amount; i++)
		{
			data[i] = (double)(chan[i + N * amount * channum] + chan[i + amount + N * amount * channum]
				+ chan[i + amount * 2 + N * amount * channum] + chan[i + amount * 3 + N * amount * channum]);
		}

		//Ƶ���ͨ�˲�
		//�˲�
		filtfilt(B, A, data, Ft_L, amount, 1, 3, 3);

		double noise = 0;
		//����ѡȡ�������ֵ�ָ���
		for (int i = 0; i < amount; i++)
		{
			noise += abs(data[i]);
		}
		noise /= amount; //�źž�����
		float MinPeakHeight = Signal_to_noise_ratio * noise;

		if (N == 0)
		{
			////memcpy(DATA, data, amount * sizeof(double));
			double* minpeaktemp = new double[amount]();
			double* dataFLU = new double[amount]();
			int shift = (int)4 * amount;
			for (int ii = 0; ii < amount; ii++)
			{
				minpeaktemp[ii] = MinPeakHeight;
				dataFLU[ii] = chan[ii + shift] * 2;
			}
			////memcpy(dataFlu, dataFLU, amount * sizeof(double));
			if (dataFLU != nullptr)delete[] dataFLU; dataFLU = nullptr;
			////memcpy(MinPeak, minpeaktemp, amount * sizeof(double));
			if (minpeaktemp != nullptr)delete[] minpeaktemp; minpeaktemp = nullptr;
		}

		//��ȡ����
		coder::array<double, 1U> result1, result2;
		// Set the size of the array.
		// Change this size to the value that the application requires.
		result1.set_size(amount);
		// Loop over the array to initialize each element.
		for (int idx0{ 0 }; idx0 < result1.size(0); idx0++)
		{
			// Set the value of the array element.
			// Change this value to the value that the application requires.
			result1[idx0] = Ft_L[idx0];
		}
		M_FP* classInstance;
		classInstance = new M_FP;
		float MinPeakDistance = SamplingRate * Pulse_interval / 1000;
		float MinPeakWidth = (float)SamplingRate * Pulse_duration / 1000;
		classInstance->my_findpeaks(result1, MinPeakHeight, MinPeakDistance, MinPeakWidth, result2);//////////////////////////
		delete classInstance;
		for (int idx0{ 0 }; idx0 < result2.size(0); idx0++)
		{
			locs.push_back(result2[idx0]-1);
			//cout << idx0 << "-" << "locs:" << locs[idx0] << "-" << data1[locs[idx0]] << endl;
		}

		if(locs.size() == 0) return 0;

		int NumOfPks = locs.size();
		int* IdexPksStart = new int[NumOfPks]();
		int* IdexPksEnd = new int[NumOfPks]();

		//ɾȥ�����ź�
		bool* locs1 = new bool[NumOfPks]();
		for (int i = 0; i < NumOfPks; i++)
		{
			locs1[i] = false;
			if (chan[(int)locs[i] + N * amount * channum] > Maximum || chan[(int)locs[i] + amount + N * amount * channum] > Maximum || chan[(int)locs[i] + amount * 2 + N * amount * channum] > Maximum || chan[(int)locs[i] + amount * 3 + N * amount * channum] > Maximum)
			{
				locs1[i] = true;
			}
		}
		//���巶Χ
		int NumOfPks1 = 0;
		for (int i = 0; i < NumOfPks; i++)
		{
			if (locs1[i] == false)
			{
				int  start_ = locs[i];
				int end_ = locs[i];

				//----������β�ж�----%
				while (start_ != 0 && end_ != amount - 1 && Ft_L[start_] > Ft_L[start_ - 1] && Ft_L[end_ + 1] < Ft_L[end_])
				{
					start_ = start_ - 1;
					end_ = end_ + 1;
				}
				double TempS = Ft_L[start_];
				double TempE = Ft_L[end_];
				if ((TempS > TempE ? TempE : TempS) > noise)
				{
					if (TempS > TempE)
					{
						while (start_ != 0 && Ft_L[start_] > TempE)
						{
							start_ = start_ - 1;
						}
					}
					else
					{
						while (end_ != amount - 1 && Ft_L[end_] > TempS)
						{
							end_ = end_ + 1;
						}
					}
				}

				IdexPksStart[NumOfPks1] = start_;
				IdexPksEnd[NumOfPks1] = end_;
				NumOfPks1++;
			}
		}
		//������ȡ�������ź�
		for (int i = 0; i < NumOfPks1; i++)
		{
			L1.push_back(Mean(chan + N * amount * channum, IdexPksStart[i], IdexPksEnd[i]));
			P1.push_back(Mean(chan + amount + N * amount * channum, IdexPksStart[i], IdexPksEnd[i]));
			M1.push_back(Mean(chan + 2 * amount + N * amount * channum, IdexPksStart[i], IdexPksEnd[i]));
			H1.push_back(Mean(chan + 3 * amount + N * amount * channum, IdexPksStart[i], IdexPksEnd[i]));
			F1.push_back(Mean(chan + 4 * amount + N * amount * channum, IdexPksStart[i], IdexPksEnd[i]));
		}
		if (true)
		{
			locs.clear();
			if (IdexPksStart != nullptr)delete[] IdexPksStart; IdexPksStart = nullptr;
			if (IdexPksEnd != nullptr)delete[] IdexPksEnd; IdexPksEnd = nullptr;
			if (locs1 != nullptr)delete[] locs1; locs1 = nullptr;
		}
	}
	return 0;
}

int PolarizaV2::Writeexcel()
{
	Stokess = new double[L1.size() * 5]();
	//double* Stokes = new double[L1.size() * 4]();
	Instrumentmatrix(M, L1, P1, M1, H1, 4, L1.size(), Stokess);
	for (int ii = 0; ii < L1.size(); ii++)
	{
		Stokess[4 * L1.size() + ii] = F1[ii];
	}
	//writeexcel(Stokess, 5, L1.size(), Ipath1);
	//cout << "Ipath1:" << Ipath1 << endl;
	cout << "L1.size():" << L1.size() << endl;
	writeTXT(Stokess, L1.size(), Ipath1);////
	return 0;
}

void PolarizaV2::free_temp()
{
	//locs.clear();
}

int PolarizaV2::clear()
{
	L1.clear();
	P1.clear();
	M1.clear();
	H1.clear();
	F1.clear();
	if (Stokess != nullptr)delete[] Stokess; Stokess = nullptr;
	return 0;
}
int PolarizaV2::free()
{
	vector<double>().swap(L1);
	vector<double>().swap(P1);
	vector<double>().swap(M1);
	vector<double>().swap(H1);
	vector<double>().swap(F1);
	vector<int>().swap(locs);
	if (data != nullptr)delete[] data; data = nullptr;
	if (Ft_L != nullptr)delete[] Ft_L; Ft_L = nullptr;
	if (A != nullptr)delete[] A; A = nullptr;
	if (B != nullptr)delete[] B; B = nullptr;
	if (M != nullptr)delete[] M; M = nullptr;
	return 0;
}
