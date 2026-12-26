#include "Utils/General/Types.h"

#ifndef MEMORYPAGE

typedef struct MemoryPage {
    struct MemoryPage* next;
    byte* data;
    u16 bytes_used;
    u16 allignment;
} MemoryPage; 

void MemoryPageInit(MemoryPage* const memory_page);
void MemoryPageClear(MemoryPage* const page);

MemoryPage* getMemoryPage(u32 index);
MemoryPage* getMemoryPageByIndex(const MemoryPage* const start, u32 amount);
MemoryPage* getLastMemoryPage(const MemoryPage* const start);
u32 getMemoryPageIndex(const MemoryPage* const page);

b8 MemoryPageSetMemory(MemoryPage* const memory_page, u32 byte_index, byte input);
b8 MemoryPageReadMemory(MemoryPage* const memory_page, u32 byte_index, byte* output);

#define MEMORYPAGE
#endif