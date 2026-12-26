#include "Utils/General/Types.h"
#include "StandartLibrary/General/Memory/MemoryManager.h"
#include "StandartLibrary/General/Memory/Memory.h"
#include "StandartLibrary/General/Memory/MemoryHandle.h"

#ifndef MEMORYACCESS

b8 memoryAccessRead(const MemoryHandle* const memory_handle, void* const output_buffer, u32 start_byte, u32 size);
b8 memoryAccessWrite(const MemoryHandle* const memory_handle, void* const input_buffer, u32 start_byte, u32 size);
b8 memoryAccessCopy(const MemoryHandle* const source, const MemoryHandle* const destination, u32 source_start_byte, u32 destination_start_byte, u32 size);

#define MEMORYACCESS
#endif