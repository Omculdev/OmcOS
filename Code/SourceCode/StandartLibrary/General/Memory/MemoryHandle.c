#include "StandartLibrary/General/Memory/MemoryHandle.h"
#include <stddef.h>

void MemoryHandleInit(MemoryHandle* const memory_handle) {
    memory_handle->data = NULL;
}

b8 MemoryHandleIsValid(const MemoryHandle* const memory_handle) {
    return memory_handle->data != NULL;
}