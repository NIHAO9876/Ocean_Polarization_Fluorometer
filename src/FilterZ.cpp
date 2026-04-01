#include "pch.h"
#include"filter.h"
FilterZ::FilterZ() :XWidth(0), XHeight(0), ANum(0), BNum(0), order(0), Zf(NULL), Fa(NULL), Fb(NULL)
{

}
FilterZ::~FilterZ()
{

}
int FilterZ::Setcofig(int Xwidth, int Xheight, int Anum, int Bnum)
{
	XWidth = Xwidth;
	XHeight = Xheight;
	ANum = Anum;
	BNum = Bnum;
	if (ANum == BNum) {       // Use input vectors directly, if possible:

		order = BNum - 1;


	}
	else {              // na differs from nb:
		order = ANum > BNum ? ANum : BNum - 1;
	}
	return 0;
}
int FilterZ::init()
{

	Zf = new double[XWidth * order]();
	memset(Zf, 0, sizeof(double) * XHeight * order);
	Fa = new double[order + 1]();
	Fb = new double[order + 1]();
	memset(Fa, 0, sizeof(double) * (order + 1));
	memset(Fb, 0, sizeof(double) * (order + 1));
	return 0;
}
int FilterZ::FilterZCore(double* X, double* A, double* B, double* Yout, std::string Rev_in)
{

	memcpy(Fa, A, sizeof(double) * ANum);
	memcpy(Fb, B, sizeof(double) * BNum);

	if (A[0] != 1.0)
	{
		NormalizeBA(Fb, Fa, ANum, BNum);
	}
	if (Rev_in == " ")
	{
		switch (order) {
		case 1:   CoreDouble2(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 2:   CoreDouble3(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 3:   CoreDouble4(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 4:   CoreDouble5(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 5:   CoreDouble6(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 6:   CoreDouble7(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		default:  CoreDoubleN(X, XWidth, XHeight, Fa, Fb, order, Zf, Yout);
		}
	}
	else if (Rev_in == "reverse")
	{
		CoreDoubleNR(X, XWidth, XHeight, Fa, Fb, order, Zf, Yout);
	}
	else
	{
		printf("%s\n", "错误，Rev_in 不为 reverse");
	}
	return 0;
}
int  FilterZ::FilterZCore(double* X, double* A, double* B, double* Z, double* Yout, std::string Rev_in)
{
	memcpy(Zf, Z, sizeof(double) * order * XHeight);
	memcpy(Fa, A, sizeof(double) * ANum);
	memcpy(Fb, B, sizeof(double) * BNum);

	if (A[0] != 1.0)
	{
		NormalizeBA(Fb, Fa, ANum, BNum);
	}
	if (Rev_in == " ")
	{
		switch (order) {
		case 1:   CoreDouble2(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 2:   CoreDouble3(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 3:   CoreDouble4(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 4:   CoreDouble5(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 5:   CoreDouble6(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		case 6:   CoreDouble7(X, XWidth, XHeight, Fa, Fb, Zf, Yout);  break;
		default:  CoreDoubleN(X, XWidth, XHeight, Fa, Fb, order, Zf, Yout);
		}

	}
	else if (Rev_in == "reverse")
	{
		CoreDoubleNR(X, XWidth, XHeight, Fa, Fb, order, Zf, Yout);
	}
	else
	{
		printf("%s\n", "错误，Rev_in 不为 reverse");
	}


	return 0;
}
int FilterZ::Free()
{

	delete[] Zf;
	delete[] Fa;
	delete[] Fb;
	return 0;
}