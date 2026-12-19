#include "StandartLibrary/General/Memory/MemoryHandle.h"
#include <stddef.h>

void MemoryHandleInit(MemoryHandle* memory_handle) {
    memory_handle->data = NULL;
}

b8 MemoryHandleIsValid(MemoryHandle* memory_handle) {
    return data != NULL;
}