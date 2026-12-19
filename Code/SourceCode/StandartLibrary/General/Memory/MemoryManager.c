#include "StandartLibrary/General/Memory/MemoryManager.h"
#include "Utils/Macros/General/UtilityMacros.h"
#include <stdbool.h>
#include <stddef.h>

b8 MemoryManagerInitMemory(MemoryManager* memory_manager) {
    if ((u32)(HEAP_START) + MEMORY_PAGE_AMOUNT * MEMORY_PAGE_REAL_SIZE_BYTES > (u32)(HEAP_END)) {
        return false;
    }

    for (u32 index = 0; index < MEMORY_PAGE_AMOUNT; index++) {
        memory_manager->pages_free[index] = true;

        if (getMemoryPage(index) == NULL) {
            continue;
        }
        
        MemoryPageInit((getMemoryPage(index)));

        (getMemoryPage(index)->data) = (byte*)(getMemoryPage(index)) + 8;
    }

    return true;
}

i64 MemoryManagerFindFreeMemoryPage(MemoryManager* memory_manager) {
    for (i64 free_page_index = 0; free_page_index < MEMORY_PAGE_AMOUNT; free_page_index++) {
        if (memory_manager->pages_free[free_page_index]) {
            return free_page_index;
        }
    }

    return INVALID_INDEX;
}

u32 MemoryManagerGetFreePageAmount(MemoryManager* memory_manager) {
    u32 free_page_amount = 0;

    for (u32 free_page_index = 0; free_page_index < MEMORY_PAGE_AMOUNT; free_page_index++) {
        if (memory_manager->pages_free[free_page_index]) {
            free_page_amount++;
        }
    }

    return free_page_amount;
}
