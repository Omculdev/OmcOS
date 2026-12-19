#include "Utils/General/Types.h"

#ifndef MEMORYPAGE

typedef struct {
    MemoryPage* next;
    byte* data;
} MemoryPage; 

void MemoryPageInit(MemoryPage* memory_page);
void MemoryPageCopy(MemoryPage* source, MemoryPage* destination);
void MemoryPageClear(MemoryPage* page);

MemoryPage* getMemoryPage(u32 index);
MemoryPage* getMemoryPageByIndex(MemoryPage* start, u32 amount);
MemoryPage* getLastMemoryPage(MemoryPage* start);
u32 getMemoryPageIndex(MemoryPage* page);

b8 MemoryPageSetMemory(MemoryPage* memory_page, u32 byte_index, byte input);
b8 MemoryPageReadMemory(MemoryPage* memory_page, u32 byte_index, byte* output);

#define MEMORYPAGE
#endif