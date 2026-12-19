#include "StandartLibrary/General/Memory/MemoryManager.h"

#ifndef MEMORY

MemoryHandle allocateMemory(MemoryManager* memory_manager, u32 amount_bytes);
byte readMemory(MemoryHandle* handle, u32 byte_index);
void writeMemory(MemoryHandle* handle, u32 byte_index, byte data);
void freeMemory(MemoryHandle* handle);

#define MEMORY
#endif