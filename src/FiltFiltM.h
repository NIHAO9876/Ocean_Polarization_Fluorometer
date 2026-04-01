#pragma once

#ifndef _FILTFILTM_H_
#define _FILTFILTM_H_
#include"filter.h"


extern "C" inline void  filterf(double* B, double* A, double* X, int Xwidth, int Xheight, int Bnum, int Anum, double* ZI, double*& Zout, double* Y, string re = " ")
{
	FilterZ* jj = new FilterZ();
	jj->Setcofig(Xwidth, Xheight, Anum, Bnum);
	jj->init();
	jj->FilterZCore(X, A, B, ZI, Y, re);
	jj->GetZf(Zout);
	jj->Free();
	delete jj;
}
//����λ�����˲�
extern "C" inline void  filtfilt(double* B, double* A, double* X, double* Y, int Xwidth, int Xheight, int Bnum, int Anum)
{
	int nb = Bnum;
	int na = Anum;
	int Order = nb > na ? nb : na;
	if (nb < Order)
	{
		B[Order - 1] = 0;
	}
	if (na < Order)
	{
		A[Order - 1] = 0;
	}
	int nEdge = 3 * (Order - 1);
	double* K = new double[(Order - 1) * (Order - 1)]();
	double* IC = new double[(Order - 1)]();
	double* IC1 = new double[(Order - 1)]();
	double* Xi = new double[nEdge]();
	double* Xf = new double[nEdge]();
	double* dum = new double[nEdge]();
	double* Ys = new double[Xwidth]();
	double* Yf = new double[nEdge]();
	double* Zi = new double[(Order - 1)]();
	double* Zs = new double[(Order - 1)]();
	for (int i = 0; i < (Order - 1); i++)
	{
		for (int j = 0; j < (Order - 1); j++)
		{
			if (i == j)
			{
				K[i + j * (Order - 1)] = 1;
			}
			else
			{
				K[i + j * (Order - 1)] = 0;
			}
		}
	}
	for (int i = 1; i < Order; i++)
	{
		K[i - 1] = A[i];
	}
	K[0] = K[0] + 1;
	for (int i = Order - 1; i < (Order - 1) * (Order - 1); i += Order)
	{
		K[i] = -1;
	}

	Matrixinver(K, A, B, IC, Order);
	double x1_2 = 2 * X[0];
	double xf_2 = 2 * X[Xwidth - 1];
	for (int i = 0; i < nEdge; i++)
	{
		Xi[i] = x1_2 - X[nEdge - i];
		Xf[i] = xf_2 - X[Xwidth - 2 - i];
	}
	for (int i = 0; i < (Order - 1); i++)
	{
		IC1[i] = IC[i] * Xi[0];
	}

	filterf(B, A, Xi, nEdge, 1, Bnum, Anum, IC1, Zi, dum);
	filterf(B, A, X, Xwidth, 1, Bnum, Anum, Zi, Zs, Ys);
	filterf(B, A, Xf, nEdge, 1, Bnum, Anum, Zs, Zs, Yf);
	for (int i = 0; i < (Order - 1); i++)
	{
		IC[i] = IC[i] * Yf[nEdge - 1];
	}
	filterf(B, A, Yf, nEdge, 1, Bnum, Anum, IC, Zi, dum, "reverse");
	filterf(B, A, Ys, Xwidth, 1, Bnum, Anum, Zi, Zi, Y, "reverse");
	if (true)
	{
		if (IC != nullptr)delete[] IC; IC = nullptr;
		if (IC1 != nullptr)delete[] IC1; IC1 = nullptr;
		if (Xi != nullptr)delete[] Xi; Xi = nullptr;
		if (Xf != nullptr)delete[] Xf; Xf = nullptr;
		if (dum != nullptr)delete[] dum; dum = nullptr;
		if (Ys != nullptr)delete[]Ys; Ys = nullptr;
		if (Yf != nullptr)delete[] Yf; Yf = nullptr;
		if (Zi != nullptr)delete[] Zi; Zi = nullptr;
		if (Zs != nullptr)delete[] Zs; Zs = nullptr;
		if (K != nullptr)delete[] K; K = nullptr;
	}
}


extern "C" inline void findpeak(double* data, int amount,
	float MinPeakHeight, float MinPeakDistance, float MinPeakWidth,
	vector<int>& locs)
{
	int TEMPindex;
	vector<int>temp01;
	for (int ii = 1; ii < amount - 1; ii++)/*�ҷ�*/
	{
		if (data[ii] > data[ii - 1] && data[ii] > data[ii + 1])//��
		{
			if (data[ii] > MinPeakHeight)
			{
				temp01.push_back(ii);
			}
		}
	}
	if (temp01.size() == 0)
	{
		return;
	}

	vector<int>temp02;
	temp02.push_back(temp01[0]);
	for (int ii = 1; ii < temp01.size(); ii++)/*�жϷ��*/
	{
		if ((temp01[ii] - temp02.back()) > MinPeakDistance)
		{
			temp02.push_back(temp01[ii]);
		}
		else
		{
			if (data[temp01[ii]] > data[temp02.back()])
				temp02.back() = temp01[ii];
		}
	}
	temp01.clear();
	if (temp02.size() == 0)
		{
			return;
		}
	int halfMinPeakWidth = floor(MinPeakWidth / 2);
	int point = 0;
	for (int ii = 0; ii < temp02.size(); ii++)
	{
		if (temp02[ii] > halfMinPeakWidth)
		{
			for (int jj = 1; jj < halfMinPeakWidth; jj++)
			{
				if (data[temp02[ii] - jj] > data[temp02[ii] - jj - 1] &&
					data[temp02[ii] + jj] > data[temp02[ii] + jj + 1])
				{
					point++;
					if (point == halfMinPeakWidth - 1)
					{
						locs.push_back(temp02[ii]);
						point = 0;
					}
				}
			}
		}
	}
	temp02.clear();
}

#endif
