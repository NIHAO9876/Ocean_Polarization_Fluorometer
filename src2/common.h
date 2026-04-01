#pragma once
#ifndef _COMMON_H_
#define _COMMON_H_
//#include <Windows.h>
#include <vector>
#include <math.h>
#include <sstream>
#include <iostream>
#include <fstream>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include<ctime>
#include <string>
#include "Eigen/Dense"
//#include<io.h>
using namespace Eigen;
using namespace std;
//��������󣬾������
extern "C" inline void  Matrixinver(double*&K, double* A, double* B, double*IC,int order)
{
	MatrixXd KK((order - 1), (order - 1));
	VectorXd AB(order - 1);
	VectorXd IC1(order - 1);
	for (int i = 0; i < (order - 1); i++)
	{

		AB(i)= (B[i+1] - A[i+1]* B[0]);
		for (int j = 0; j < (order - 1); j++)
		{
			KK(i,j)= K[j+i* (order - 1)];
		}

	}
	IC1 = AB.transpose() * KK.inverse();

	for (int i = 0; i < (order - 1); i++)
	{
		IC[i] = IC1(i);
	}
}
//����ļ��ֽ���
extern "C" inline int Getfilesize(const char* filename)
{

	FILE* fp = fopen(filename, "r");
	if (!fp)return -1;
	fseek(fp, 0L, SEEK_END);
	int size= ftell(fp);
	fclose(fp);

	return size;
}
template<class T>
double Mean(T*P,int start,int end)
{
	double means=0;
	for (int i = start; i <= end; i++)
	{
		means += (double)P[i];
	}
	means /= (end - start+1);
	return means;
}

template<class T>
void Input_data(T* P, unsigned int row, unsigned int col, unsigned int depth, int shft, const char* s1)
{
	FILE* fid0 = fopen(s1, "rb");
	if (fid0 == NULL)
	{
		//std::cout << "Open error !!!" << std::endl;
		std::fclose(fid0);
	}
	//int shft = 0;
	fseek(fid0, shft, SEEK_CUR);

	memset(P, 0, sizeof(T));
	fread(P, row * col * depth * sizeof(T), 1, fid0);
	fclose(fid0);
}

//////���·�����ļ���
////extern "C" inline void getFiles(string path, vector<string>&files)
////{
////	int filesize = 0;
////	string temp;
////	long long Handle;
////	intptr_t   hFile = 0;//�ļ�������������������
////	struct _finddata_t fileinfo;//�ļ���Ϣ
////	string p;
////	if ((hFile = _findfirst(p.assign(path).append("//*").c_str(), &fileinfo)) != -1)
////		//������ҵ���һ���ļ�
////	{
////		do
////		{
////			filesize = 0;
////			temp = fileinfo.name;
////			struct _finddata_t FileInfo;
////			Handle = _findfirst(p.assign(path).append("//" + temp + string("//*.bin")).c_str(), &FileInfo);
////			if (-1 == Handle)
////			{
////				filesize = 0;
////			}
////			else
////			{
////				filesize += 1;
////			}
////			if (Handle != -1)
////			{
////				while (!_findnext(Handle, &FileInfo))
////				{
////					filesize += 1;
////				}
////			}
////			if ((fileinfo.attrib & _A_SUBDIR) && filesize > 0)//������ļ���
////			{
////				if (strcmp(fileinfo.name, ".") != 0 && strcmp(fileinfo.name, "..") != 0)
////				{
////					files.push_back(p.assign(path).append("\\").append(fileinfo.name));
////				}
////			}
////			else//������ļ�
////			{
////				//files.push_back(p.assign(path).append("\\").append(fileinfo.name));
////			}
////		} while (_findnext(hFile, &fileinfo) == 0);    //��Ѱ�ҵ������ļ�
////
////		_findclose(hFile);    //�������ң��رվ��
////		_findclose(Handle);
////	}
////}
#endif
