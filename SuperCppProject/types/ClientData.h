#include <WinSock2.h>
#include <string>

#pragma once

struct Client {
	ULONG host;
	u_short voice_call_port;
	std::string name;
};