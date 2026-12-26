#include "StandartLibrary/General/Memory/MemoryPage.h"

#ifndef MEMORYHANDLE

typedef struct {
    MemoryPage* data;
} MemoryHandle;

void MemoryHandleInit(MemoryHandle* const memory_handle);
b8 MemoryHandleIsValid(const MemoryHandle* const memory_handle);

#define MEMORYHANDLE
#endif