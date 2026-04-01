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
        
        ////区分下潜次数
        const char* file_number = "/home/root/file_number.txt";
        char buf[100];
        char buff[100];
        char text0[] = "number";
        ifstream infile;
        infile.open(file_number, ios::in);
        infile.getline(buf, sizeof(buf));
        if (machine::match(buf, text0) != "unmatch")
        {
            strcpy(buff, machine::match(buf, text0).data());
            machine::number = std::atof(buff);
        }
        infile.close();
        cout<<"number"<<machine::number<<endl;
        int number_next = machine::number + 1;
        ofstream fout(file_number, ios::trunc);
        fout<< "number=" + to_string(number_next);
        fout << flush; fout.close();

	//从配置文件中读取配置信息，进行各种初始化
	machine::InitialSetting();
        
        //std::this_thread::sleep_for(std::chrono::milliseconds(5000));

        int fd, ret;
        /* 打开设备 */
        fd = open("/dev/led", O_RDWR);
        if(0 > fd)
        {
	    printf("file /dev/led open failed!\r\n");
            return -1;
        }
        /* 继电器通电 */
        unsigned char buf_ = 1;
        ret = write(fd, &buf_, 1);
        if(0 > ret)
        {
	    printf("Open LED Failed!\r\n");
	    close(fd);
	    return -1;
        }
        close(fd);
        std::this_thread::sleep_for(std::chrono::seconds(10));//接通后等待10秒
	//while循环，包含测试通信、采集、控制继电器通断电，采集完成后退出
	while (true)
	{
		status = machine::ContactTest();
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
			//for (int i = 0; i < 2; i++)
			//{
			//	status = machine::ContactTest();
			//	if (status)break;
			//}
			//if (status)
			//{
			//	continue;
			//}
			//else
			//{
				status = machine::OFF_ON();
				if (status)continue;
				else return -1;
			//}
		}
	}

	return 0;
}
