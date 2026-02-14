#include <iostream>
#include <map>
#include <vector>
#include <mutex>
#include <WinSock2.h>
#include <WS2tcpip.h>
#include "call.h"

#include "../serialize/serialize.h"


	bool CallHandler::start() {
		sockaddr_in local{};

		started = true;

		s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

		if (s == INVALID_SOCKET) {
			std::cerr << "socket failed" << std::endl;
			return false;
		}

		int opt = 1;
		setsockopt(s, SOL_SOCKET, SO_BROADCAST,
			(char*)&opt, sizeof(opt));

		local.sin_family = AF_INET;
		local.sin_port = htons(40000);
		local.sin_addr.s_addr = INADDR_ANY;

		broadcast_addr.sin_family = AF_INET;
		broadcast_addr.sin_port = htons(40000);
		broadcast_addr.sin_addr.s_addr = INADDR_BROADCAST;

		if (bind(s, (sockaddr*)&local, sizeof(local)) != 0) {
			std::cerr << "bind failed: " << WSAGetLastError() << std::endl;
			closesocket(s);
			return false;
		}

		th = std::thread(&CallHandler::listen, this);

		std::cout << "socket started" << std::endl;
		started = true;
		return true;
	}

	bool CallHandler::stop() {
		closesocket(s);
		started = false;

		if (th.joinable()) {
			th.join();
		}
		std::cout << "stopped" << std::endl;
		return false;
	}
	//[name_len:uint16][name][msg_len:uint32][msg]
	void CallHandler::broadcast() {
		std::vector<uint8_t> buff;

		PearMessage pearMessage{"username228", "super message"};

		serializeMessage(pearMessage, buff);

		sendto(s, (char*)buff.data(), buff.size(), NULL, (sockaddr*)&broadcast_addr, sizeof(sockaddr_in));
	}

	void CallHandler::listen() {
		while (started) {
			sockaddr_in from{};
			int from_len = sizeof(from);
			uint8_t result[1500]{};

			int recived = recvfrom(s, (char*)&result, sizeof(result), NULL, (sockaddr*)&from, &from_len);

			if (recived <= 0) {
				continue;
			}

			PearMessage message{};

			deserializeMessage((uint8_t*)&result, recived, message);

			std::lock_guard<std::mutex> loc(mtx);

			char ip[INET_ADDRSTRLEN];
			DWORD ip_len = sizeof(ip);
			WSAAddressToStringA((sockaddr*)&from, sizeof(from), NULL, ip, &ip_len);

			std::cout << "recived name: " << message.name << " recived msg: " << message.msg << " from: " << ip << std::endl;
		}
	}

	std::map<std::string, Client> CallHandler::getUserList() {
		std::lock_guard<std::mutex> loc(mtx);
		return user_list;
	}