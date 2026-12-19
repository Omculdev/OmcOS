#include "StandartLibrary/General/Memory/MemoryPage.h"

#ifndef MEMORYHANDLE

typedef struct {
    MemoryPage* data;
} MemoryHandle;

void MemoryHandleInit(MemoryHandle* memory_handle);
b8 MemoryHandleIsValid(MemoryHandle* memory_handle);

#define MEMORYHANDLE
#endif