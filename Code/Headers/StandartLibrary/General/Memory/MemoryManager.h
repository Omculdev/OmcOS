#include "StandartLibrary/General/Memory/MemoryPage.h"
#include "Utils/Macros/Memory/MemoryConstants.h"
#include "StandartLibrary/General/Memory/MemoryHandle.h"
#include "Utils/General/Types.h"

#ifndef MEMORYMANAGING

typedef struct {
    b8 pages_free[MEMORY_PAGE_AMOUNT];
} MemoryManager;

i64 MemoryManagerFindFreeMemoryPage(const MemoryManager* const memory_manager);
b8 MemoryManagerInitMemory(MemoryManager* const memory_manager);  
u32 MemoryManagerGetFreePageAmount(const MemoryManager* const memory_manager);

#define MEMORYMANAGING
#endif