
#pragma once
//#pragma comment(lib, "ws2_32.lib")

#include "Poco/Net/Socket.h"
#include "Poco/Net/StreamSocket.h"
#include "Poco/Net/ServerSocket.h"
#include "Poco/Net/SocketAddress.h"
#include "Poco/Net/NetException.h"
#include "Poco/Timespan.h"

#include "include.h"

#include <thread>
#include <atomic>
#include <string>
#include <chrono>
#include <mutex>

#include<iostream>

using Poco::Net::Socket;
using Poco::Net::StreamSocket;
using Poco::Net::SocketAddress;
using Poco::Net::NetException;
using Poco::Net::ConnectionRefusedException;
using Poco::Net::InvalidSocketException;
using Poco::Timespan;
using Poco::TimeoutException;
using Poco::IOException;

const int RECV_BUF_SIZE = 1024;
const int SEND_BUF_SIZE = 1024;

class RegClient
{
public:
	RegClient();
	~RegClient();

	int Connect(const char* ip, int port, int timeout_ms);
	void Close();

	int WritePL(u32 addr, u32 data);
	int ReadPL(u32 addr, u32* data, int timeout_ms);

	int WritePS(u32 addr, u32 data);
	int ReadPS(u32 addr, u32* data, int timeout_ms);

	int WritePSStream(u32 addr, char* data, int size);

private:
	int Send(char* data, int length);
	void ReceiveThread();

public:
	ON_RS232_RECV_EVENT on_rs232_recv = nullptr;
	ON_RS485_RECV_EVENT on_rs485_recv = nullptr;
        string id;
	uchar commandCode;

private:
	StreamSocket ss;
	char* recv_buf;
	std::atomic_bool recv_thread_running;
	std::atomic_bool recv_wait;
	std::mutex mute;
	bool read_busy;
};

RegClient::RegClient()
{
	recv_buf = new char[12];
        commandCode = 0;
}

RegClient::~RegClient()
{
	ss.close();
	recv_thread_running = false;
	delete[] recv_buf;
}

//-------------------------------------------------------------------------------------
// 
//-------------------------------------------------------------------------------------

inline int RegClient::Connect(const char* ip, int port, int timeout_ms)
{
	SocketAddress sa(ip, port);

	//Connect
	Timespan timeout(timeout_ms * 1000);//us
	try
	{
		ss.connect(sa, timeout);
	}
	catch (ConnectionRefusedException&)
	{
		return -1;
	}
	catch (NetException&)
	{
		return -2;
	}
	catch (TimeoutException&)
	{
		return -3;
	}
	catch (const exception& e)
	{
		return -4;
	}

	//set timeout
	Timespan timeout1(2000 * 1000);//100ms
	Timespan timeout2(2000 * 1000);//100ms
	ss.setReceiveTimeout(timeout1);
	ss.setSendTimeout(timeout2);

	//set buffer size
	ss.setReceiveBufferSize(RECV_BUF_SIZE);
	ss.setSendBufferSize(SEND_BUF_SIZE);

	//set nodelay
	ss.setNoDelay(true);

	//recv thread
	recv_thread_running = true;
	std::thread t(&RegClient::ReceiveThread, this);
	t.detach();

	//
	read_busy = false;

	return 0;
}

inline void RegClient::Close()
{
	recv_thread_running = false;
	std::this_thread::sleep_for(std::chrono::seconds(1));
	ss.close();
}

//-------------------------------------------------------------------------------------
// PL
//-------------------------------------------------------------------------------------


inline int RegClient::WritePL(u32 addr, u32 data)
{
	int ret;

	mute.lock();

	uint buff[3] = { CMD_PL_WR,addr,data };
	ret = Send((char*)buff, 12);

	mute.unlock();

	if (ret != 12)
		return ERR_REG_WR;

	return 0;
}

inline int RegClient::ReadPL(u32 addr, u32* data, int timeout_ms)
{
	int ret;

	while (read_busy) {
		this_thread::sleep_for(chrono::milliseconds(1));
	}
	read_busy = true;

	//write read cmd
	recv_wait = true;
	//mute.lock();

	u32 buff[3] = { CMD_PL_RD,addr,0 };
	ret = Send((char*)buff, 12);

	//mute.unlock();

	if (ret != 12) {
		read_busy = false;
		return ERR_REG_RD;
	}

	//wait recv
	auto start = std::chrono::system_clock::now();
	while (recv_wait)
	{
		auto end = std::chrono::system_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		if (duration.count() > timeout_ms)
		{
			read_busy = false;
			return ERR_REG_RD_TIMEOUT;
		}

		this_thread::sleep_for(chrono::milliseconds(1));
	}

	//mute.unlock();

	//read buf
	u32 recv_addr = ((u32*)recv_buf)[1];
	u32 recv_data = ((u32*)recv_buf)[2];

	if (recv_addr == addr)
		*data = recv_data;
	else {
		read_busy = false;
		return ERR_REG_RD_DATA;
	}

	read_busy = false;

	return 0;
}

//-------------------------------------------------------------------------------------
// PS
//-------------------------------------------------------------------------------------

inline int RegClient::WritePS(u32 addr, u32 data)
{
	int ret;

	mute.lock();

	uint buff[3] = { CMD_PS_WR,addr,data };
	ret = Send((char*)buff, 12);

	mute.unlock();

	if (ret != 12)
		return ERR_REG_WR;

	return 0;
}



inline int RegClient::ReadPS(u32 addr, u32* data, int timeout_ms)
{
	int ret;

	//write read cmd

	recv_wait = true;

	mute.lock();

	u32 buff[3] = { CMD_PS_RD,addr,0 };
	ret = Send((char*)buff, 12);

	mute.unlock();

	if (ret != 12) return ERR_REG_RD;

	//wait recv
	auto start = std::chrono::system_clock::now();
	while (recv_wait)
	{
		auto end = std::chrono::system_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		if (duration.count() > timeout_ms)
		{
			return ERR_REG_RD_TIMEOUT;
		}

		this_thread::sleep_for(chrono::milliseconds(1));
	}


	u32 recv_addr = ((u32*)recv_buf)[1];
	u32 recv_data = ((u32*)recv_buf)[2];

	if (recv_addr == addr)
		*data = recv_data;
	else
		return ERR_REG_RD_DATA;

	return 0;
}

//-------------------------------------------------------------------------------------
// STREAM
//-------------------------------------------------------------------------------------
inline int RegClient::WritePSStream(u32 addr, char* data, int size)
{
	int ret;

	mute.lock();

	char* buff = new char[size + 12];
	buff[0] = addr;
	buff[1] = addr >> 8;
	buff[2] = addr >> 16;
	buff[3] = addr >> 24;

	buff[4] = size;
	buff[5] = size >> 8;
	buff[6] = size >> 16;
	buff[7] = size >> 24;

	buff[8] = 0;
	buff[9] = 0;
	buff[10] = 0;
	buff[11] = 0;

	memcpy(buff + 12, data, size);


	ret = Send((char*)buff, size + 12);

	mute.unlock();

	delete[] buff;

	if (ret != size + 12)
		return ERR_REG_WR_STREAM;

	return 0;
}


//-------------------------------------------------------------------------------------
// 
//-------------------------------------------------------------------------------------

/*����>0:Ϊ���ͳɹ�����*/
inline int RegClient::Send(char* data, int length)
{
	int n;
	try
	{
		n = ss.sendBytes(data, length);
		return n;
	}
	catch (TimeoutException&)
	{
		//std::cout << "send time out" << std::endl;
		return -1;
	}
	catch (InvalidSocketException&)
	{
		//std::cout << "invalid socket exception" << std::endl;
		return -2;
	}
	catch (IOException&)
	{
		//std::cout << "write io exception" << std::endl;
		return -3;
	}

	return 0;
}


inline void RegClient::ReceiveThread()
{
	while (recv_thread_running)
	{
		if (ss.available() >= 12)
		{
			memset(recv_buf, 0, 12);
			ss.receiveBytes(recv_buf, 12);

			u32* p = (u32*)recv_buf;

			if (p[0] == 0)
			{
				if(recv_wait)recv_wait = false;
			}
			else if (p[0] == CMD_RS232_DAT_STREAM)
			{
				if (!on_rs232_recv) return;
				on_rs232_recv((uchar)p[2]);
			}
			else if (p[0] == CMD_RS485_DAT_STREAM)
			{
				if (!on_rs485_recv) return;
				on_rs485_recv((uchar)p[2], id, commandCode);
			}


		/*	if (recv_wait)
			{
				memset(recv_buf, 0, 12);
				ss.receiveBytes(recv_buf, 12);
				recv_wait = false;
			}
			else
			{
				ss.receiveBytes(recv_buf, 12);
			}*/
		}
		else
		{

			std::this_thread::sleep_for(std::chrono::microseconds(1000));
		}
	}
}



