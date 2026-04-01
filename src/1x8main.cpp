#include"machine.hpp"


int main()
{
	bool status = true;

        Py_Initialize();
	if (!Py_IsInitialized())
	{
		printf("initial fail!");
		return 0;
	}

	//采集卡初始配置文件路径
	const char* initialFileName = "/home/root/InitialSettings.txt";
	machine::initialFileName = initialFileName;
	const char* initialFileName2 = "/home/root/InitialSettings_ComputeModule.txt";
	PolarizaV2::initialFileName = initialFileName2;

	//从配置文件中读取配置信息，进行各种初始化
	machine::InitialSetting();

	//while循环，包含测试通信、采集、控制继电器通断电，采集完成后退出
	while (true)
	{
		status = true;//machine::ContactTest();
		if (status)
		{
			status = machine::Open();

			status = machine::DataGettingReady();

			double start = clock();

			//采集或计算策略
			//第一种
			status = machine::IsCycle();//多些try catch块
			//第二种
			//machine::RealtimeAnalyze();
			//if(某种偏振态效果好)IsCycle();
			//IsCycle()结束后，返回RealtimeAnalyze();
			//if (!status)continue;

			double end = clock();
			cout<< "time-IsCycle():" << (end - start) / CLOCKS_PER_SEC << endl;

			machine::ADC_Stop();

			machine::Close();
                        
                        Py_Finalize();

			//手动释放内存空间
			machine::FreeMachine();
			cout << "...Finished..." << endl;
			return 0;
		}
		else
		{
			for (int i = 0; i < 2; i++)
			{
				status = machine::ContactTest();
				if (status)break;
			}
			if (status)
			{
				continue;
			}
			else
			{
				status = machine::OFF_ON();
				if (status)continue;
				else return -1;
			}
		}
	}

	return 0;
}
