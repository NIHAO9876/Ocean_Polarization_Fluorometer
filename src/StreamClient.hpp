#pragma once
#pragma comment(lib, "ws2_32.lib")

#include "Poco/Net/Socket.h"
#include "Poco/Net/StreamSocket.h"
#include "Poco/Net/ServerSocket.h"
#include "Poco/Net/SocketAddress.h"
#include "Poco/Net/NetException.h"
#include "Poco/Timespan.h"

#include "include.h"
#include<iostream>

#include <thread>
#include <atomic>
#include <string>
#include <chrono>
#include <mutex>

using Poco::Net::Socket;
using Poco::Net::StreamSocket;
using Poco::Net::SocketAddress;
using Poco::Net::NetException;
using Poco::Net::ConnectionRefusedException;
using Poco::Net::InvalidSocketException;
using Poco::Timespan;
using Poco::TimeoutException;
using Poco::IOException;

using namespace std;

class StreamClient
{
public:
	StreamClient();
	~StreamClient();
	int Connect(const char* ip, int port, int timeout_ms);
	void Close();
	int Read(char* data, long bytes, int timeout_ms);

	//Event
	void RecvEventStart(int size, ON_RECV_EVENT on_recv);
	void RecvEventStop();
        void ClearStream();


private:
	int Send(char* data, int length);
	void ReceiveThread();
	
public:
	char* event_buf;

private:
	StreamSocket ss;
	char* recv_buf;
	char* prbuf;

	atomic_long recv_remain;
	atomic_long recv_ok;
	std::atomic_bool recv_thread_running;
	std::atomic_bool recv_wait;
	std::mutex mute;
	
	//EVENT
	atomic_bool mode_event;
	atomic_int on_recv_bytes;
	ON_RECV_EVENT s_on_recv;	
	u64* s_on_recv_data;

	//
	const int RECV_BUF_SIZE = 16 * 1024 * 1024;//32MB
	const int SEND_BUF_SIZE = 64 * 1024;
	const int EVENT_BUF_SIZE = 16 * 1024 * 1024;
};

StreamClient::StreamClient()
{
        mode_event = false;////////////////////////
	recv_wait = false;/////////////////////////
	//recv_buf = new char[RECV_BUF_SIZE];
	event_buf = new char[EVENT_BUF_SIZE];
}


StreamClient::~StreamClient()
{
	recv_thread_running = false;
	//delete[] recv_buf;
}

inline int StreamClient::Connect(const char * ip, int port, int timeout_ms)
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

	//set timeout
	Timespan timeout1(2000 * 1000);//1000ms
	Timespan timeout2(2000 * 1000);//1000ms
	ss.setReceiveTimeout(timeout1);
	ss.setSendTimeout(timeout2);

	//set buffer size
	ss.setReceiveBufferSize(RECV_BUF_SIZE);
	ss.setSendBufferSize(SEND_BUF_SIZE);

	//set nodelay
	ss.setNoDelay(true);

	//recv thread
	recv_thread_running = true;
	std::thread t(&StreamClient::ReceiveThread, this);
	t.detach();


	return 0;
}

inline void StreamClient::Close()
{
	recv_thread_running = false;
	std::this_thread::sleep_for(std::chrono::seconds(5));
	ss.close();
}


//-------------------------------------------------------------------------------------
// Event
//-------------------------------------------------------------------------------------


//ÿ�յ����ֽ�,eventһ��
inline void StreamClient::RecvEventStart(int size, ON_RECV_EVENT on_recv)
{
	mode_event = true;
	on_recv_bytes = size;
	s_on_recv = on_recv;

	//
	ClearStream();
}

inline void StreamClient::RecvEventStop()
{
	mode_event = false;
}

inline int StreamClient::Read(char* data, long bytes, int timeout_ms)
{
	//
	recv_remain = bytes;
	recv_ok = 0;
	prbuf = data;
	mode_event = false;

	//clear
	ClearStream();

	//wait
	recv_wait = true;
	auto start = std::chrono::system_clock::now();
	while (recv_wait)
	{
		auto end = std::chrono::system_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		if (duration.count() > timeout_ms)
		{
			recv_wait = false;
			return -1;
		}

		this_thread::sleep_for(chrono::milliseconds(1));
	}

	return 0;
}



//-------------------------------------------------------------------------------------
// Send
//-------------------------------------------------------------------------------------

inline int StreamClient::Send(char * data, int length)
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
		cout << "StreamClient write io exception" << endl;
		return -3;
	}

	return 0;
}


//-------------------------------------------------------------------------------------
// ReceiveThread
//-------------------------------------------------------------------------------------

inline void StreamClient::ReceiveThread()
{
	int len;
	int available;
	while (recv_thread_running)
	{
		available = ss.available();


		if (mode_event)
		{
			if (available >= on_recv_bytes)
			{
				ss.receiveBytes(event_buf, on_recv_bytes);
				while (s_on_recv(event_buf, on_recv_bytes));
			}
		}
		else if (recv_wait)
		{
			if (available > 0)
			{
				len = recv_remain > RECV_BUF_SIZE ? RECV_BUF_SIZE : (int)recv_remain;
				if (available >= len)
				{
					//memset(recv_buf, 0, len);
					ss.receiveBytes(prbuf + recv_ok, len);
					recv_ok += len;
					recv_remain -= len;

					if (recv_remain == 0)
						recv_wait = false;
				}
			}
		}
		else
		{
			ClearStream();
			//
		}

		std::this_thread::sleep_for(std::chrono::microseconds(500));
	}
}







inline void StreamClient::ClearStream()
{
	int available = ss.available();
	if (available > 0)
	{
		char* buff = new char[available];
		ss.receiveBytes(buff, available);
		delete[] buff;
	}
}
