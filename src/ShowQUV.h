#pragma once
#ifndef _SHOWQUV_H_
#define _SHOWQUV_H_
#include "Eigen/Dense"
//#include "xlnt/xlnt.hpp"
using namespace Eigen;

//��������
extern "C" inline void  Instrumentmatrix(double*MM, std::vector<double>&L, std::vector<double>&P, std::vector<double>&M, std::vector<double>&H,int Knum,int APMHnum,double* Stokes)
{
	MatrixXd mm(Knum, Knum);
	MatrixXd APMH(4, APMHnum);
	MatrixXd out(4, APMHnum);
	for (int i = 0; i < (Knum); i++)
	{
		for (int j = 0; j < (Knum); j++)
		{
			mm(i, j) = MM[j + i * Knum];
		}

	}
	for (int j = 0; j < (APMHnum); j++)
	{
		APMH(0, j) = L[j];
		APMH(1, j) = P[j];
		APMH(2, j) = M[j];
		APMH(3, j) = H[j];
	}
	out = (mm).inverse()*APMH;
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < APMHnum; j++)
		{
			Stokes[j + i * APMHnum] = out(i, j);
		}
	}
}
/*extern "C" inline void  writeexcel(double*Stokes,int width,int height,string path)
{
	try
	{
		xlnt::workbook wb;
		xlnt::worksheet sheetMain = wb.active_sheet();

		//������д��
		for (int i = 0; i < width; i++)
		{
			for (size_t j = 0; j < height; j++)
			{
				sheetMain.cell(i + 1, j+1).value((double)Stokes[j+i* height]);
			}
		
		}
		wb.save(path.c_str());
	}
	catch (std::exception e)
	{
		std::string s = e.what();
	}
}*/

extern "C" inline void writeTXT(double* Stokes, int height, string path)
{
	ofstream fout(path, ios::app);
	fout << height << "\n";
	for (int ii = 0; ii < height; ii++)
	{
		fout << Stokes[ii] << " " << Stokes[height+ii] << " " << Stokes[height*2 + ii]
			<< " " << Stokes[height*3 + ii] << " " << Stokes[height*4 + ii] << "\n";
	}
	fout << flush; fout.close();
}
#endif
