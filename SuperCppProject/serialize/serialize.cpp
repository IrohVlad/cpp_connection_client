#include <WinSock2.h>
#include <string>
#include <vector>

#include "../types/PearMessage.h"
#include "serialize.h"

void deserializeMessage(uint8_t* result, size_t len, PearMessage &message) {
	std::vector<uint8_t> buff;

	buff.insert(buff.begin(), result, result + len);

	const uint8_t* p = buff.data();

	uint16_t name_len;
	memcpy(&name_len, p, 2);
	p += 2;
	name_len = ntohs(name_len);

	std::string name((char*)p, name_len);
	message.name = name;
	p += (int)name_len;

	uint32_t msg_len;
	memcpy(&msg_len, p, 4);
	p += 4;
	msg_len = ntohl(msg_len);

	std::string msg((char*)p, msg_len);
	message.msg = msg;
	p += (int)msg_len;
}

void serializeMessage(PearMessage input, std::vector<uint8_t> &result) {
	uint16_t name_len = htons(input.name.size());
	uint32_t msg_len = htonl(input.msg.size());

	result.insert(result.end(), (uint8_t*)&name_len, (uint8_t*)&name_len + 2);
	result.insert(result.end(), input.name.begin(), input.name.end());
	result.insert(result.end(), (uint8_t*)&msg_len, (uint8_t*)&msg_len + 4);
	result.insert(result.end(), input.msg.begin(), input.msg.end());
}