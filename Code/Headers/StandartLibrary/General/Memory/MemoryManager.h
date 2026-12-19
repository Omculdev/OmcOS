#include "StandartLibrary/General/Memory/MemoryPage.h"
#include "Utils/Macros/Memory/MemoryConstants.h"
#include "StandartLibrary/General/Memory/MemoryHandle.h"
#include "Utils/General/Types.h"

#ifndef MEMORYMANAGING

typedef struct {
    b8 pages_free[MEMORY_PAGE_AMOUNT];
} MemoryManager;

i64 MemoryManagerFindFreeMemoryPage(MemoryManager* memory_manager);
b8 MemoryManagerInitMemory(MemoryManager* memory_manager);  
u32 MemoryManagerGetFreePageAmount(MemoryManager* memory_manager);

#define MEMORYMANAGING
#endif