#include "StandartLibrary/General/Memory/MemoryManager.h"
#include "StandartLibrary/General/Memory/MemoryPage.h"
#include "StandartLibrary/General/Memory/MemoryHandle.h"

#ifndef MEMORY

MemoryHandle allocateMemory(MemoryManager* const memory_manager, u32 amount_bytes);
b8 readMemory(const MemoryHandle* const handle, u32 byte_index, byte* output);
b8 writeMemory(const MemoryHandle* const handle, u32 byte_index, byte data);
b8 freeMemory(MemoryManager* const memory_manager, MemoryHandle* const handle);

#define MEMORY
#endif