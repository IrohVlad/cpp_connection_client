#include <WinSock2.h>
#include <string>
#include <vector>

#include "../types/PearMessage.h"

void deserializeMessage(uint8_t* result, size_t len, PearMessage& message);

void serializeMessage(PearMessage input, std::vector<uint8_t> &result);