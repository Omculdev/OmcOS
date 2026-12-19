#include "StandartLibrary/General/Memory/MemoryPage.h"
#include "Utils/Macros/Memory/MemoryConstants.h"
#include <stddef.h>
#include <stdbool.h>

void MemoryPageInit(MemoryPage* memory_page) {
    memory_page->next = NULL;
    memory_page->data = NULL;
}

void MemoryPageCopy(MemoryPage* source, MemoryPage* destination) {
    for (u32 index = 0; index < MEMORY_PAGE_SIZE_BYTES; index++) {
        destination->data[index] = source->data[index];
    }
}

void MemoryPageClear(MemoryPage* memory_page) {
    memory_page->next = NULL;

    for (u32 index = 0; index < MEMORY_PAGE_SIZE_BYTES; index++) {
        memory_page->data[index] = 0;
    }
}

MemoryPage* getMemoryPage(u32 index) {
    if (index >= MEMORY_PAGE_AMOUNT) { 
        return NULL;
    }

    return (MemoryPage*)((byte*)(HEAP_START) + MEMORY_PAGE_REAL_SIZE_BYTES * index);
}

MemoryPage* getMemoryPageByIndex(MemoryPage* start, u32 amount) {
    MemoryPage* current_page = start;

    for (u32 index = 0; index < amount; index++) {
        if (current_page->next == NULL) {
            return NULL;
        }

        current_page = current_page->next;
    }

    return current_page;
}

MemoryPage* getLastMemoryPage(MemoryPage* start) {
    MemoryPage* current_page = start;

    while (current_page->next != NULL) {
        current_page = current_page->next;
    }

    return current_page;
}

u32 getMemoryPageIndex(MemoryPage* page) {
    return (u32)((byte*)(page) - (byte*)(HEAP_START)) / MEMORY_PAGE_SIZE_BYTES;
}

b8 MemoryPageSetMemory(MemoryPage* memory_page, u32 byte_index, byte input) {
    if (byte_index > MEMORY_PAGE_SIZE_BYTES) {
        return false;
    }

    memory_page->data[byte_index] = input;
    return true;
}

b8 MemoryPageReadMemory(MemoryPage* memory_page, u32 byte_index, byte* output) {
    if (byte_index > MEMORY_PAGE_SIZE_BYTES) {
        return false;
    }

    *output = memory_page->data[byte_index];
    return true;
}