#pragma once
/*************************************************
Copyright:
Author:张章
Date:2010-08-25
Description:实现matlab的filter函数的功能
Be careful：Z的大小必须大于A与B的最大空间-1
             "reverse":翻转信号
**************************************************/
#ifndef _FILTER_H_
#define _FILTER_H_
#include"FilterCore.h"
class FilterZ
{
public:
	FilterZ();
	~FilterZ();
	int Setcofig(int Xwidth, int Xheight,int Anum,int Bnum);
	int init();

	int FilterZCore(double*X,double*A,double*B,double* Yout, std::string Rev_in= " ");
	int  FilterZCore(double* X, double* A, double* B, double*Z,double*Yout, std::string Rev_in = " ");
	int Free();

	void GetZf(double*Zout)
	{
		memcpy(Zout, this->Zf, sizeof(double) * this->order * this->XHeight);
	}
private:
	int XWidth;
	int XHeight;
	int ANum;
	int BNum;
	int order;
	double* Zf;
	double* Fa;
	double* Fb;
};
#endif
