#include "Memory.h"
#include <cstring>

void Memory::MemSet(void* dest, const uint8 byte, uint64 size)
{
	std::memset(dest, byte, size);
}
