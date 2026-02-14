#include <iostream>
#include <map>
#include <mutex>
#include <WinSock2.h>
#include <WS2tcpip.h>

#include "../types/ClientData.h"
#include "../types/PearMessage.h"

//void serializePearPakege();

class CallHandler {
	SOCKET s = INVALID_SOCKET;
	std::map<std::string, Client> user_list;
	std::mutex mtx;
	sockaddr_in broadcast_addr;
	bool started = false;
	std::thread th;

public:
	bool start();

	bool stop();

	void broadcast();

	void listen();

	std::map<std::string, Client> getUserList();
};