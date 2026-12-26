#include "StandartLibrary/General/Memory/Memory.h"
#include "StandartLibrary/General/Memory/MemoryPage.h"
#include "Utils/Macros/General/UtilityMacros.h"
#include "Utils/General/Types.h"
#include "StandartLibrary/General/Memory/MemoryManager.h"
#include <stddef.h>
#include <stdbool.h>

MemoryHandle allocateMemory(MemoryManager* const memory_manager, u32 amount_bytes) {
    u32 required_page_amount = 0;
    if (amount_bytes % MEMORY_PAGE_SIZE_BYTES == 0) {
        required_page_amount = amount_bytes/MEMORY_PAGE_SIZE_BYTES; 
    }
    else {
        required_page_amount = amount_bytes/MEMORY_PAGE_SIZE_BYTES + 1;
    }

    if (required_page_amount > MemoryManagerGetFreePageAmount(memory_manager)) {
        MemoryHandle new_memory_handle;
        MemoryHandleInit(&new_memory_handle);
        return new_memory_handle;
    }

    i64 amount_remaining = amount_bytes;
    u32 index = 0;
    MemoryHandle new_memory_handle;
    MemoryHandleInit(&new_memory_handle);

    while (amount_remaining > 0) {
        i64 free_index = MemoryManagerFindFreeMemoryPage(memory_manager);
        if (free_index == INVALID_INDEX) {
            freeMemory(memory_manager, &new_memory_handle);
            new_memory_handle.data = NULL;
            break;
        }

        if (index == 0) {
            new_memory_handle.data = getMemoryPage(free_index);
        }
        else if (index == 1) { 
            new_memory_handle.data->next = getMemoryPage(free_index);
        }
        else {
            getMemoryPageByIndex(new_memory_handle.data, index-1)->next = getMemoryPage(free_index);
        }

        MemoryPageClear(getMemoryPage(free_index));
        memory_manager->pages_free[free_index] = false;
        amount_remaining -= MEMORY_PAGE_SIZE_BYTES;
        index++;
    }

    return new_memory_handle;
}

b8 readMemory(const MemoryHandle* const handle, u32 byte_index, byte* output) {
    u32 page_number = byte_index / MEMORY_PAGE_SIZE_BYTES;
    u32 byte_number = byte_index % MEMORY_PAGE_SIZE_BYTES;

    return MemoryPageReadMemory(getMemoryPageByIndex(handle->data, page_number), byte_number, output);
}

b8 writeMemory(const MemoryHandle* const handle, u32 byte_index, byte input) {
    u32 page_number = byte_index / MEMORY_PAGE_SIZE_BYTES;
    u32 byte_number = byte_index % MEMORY_PAGE_REAL_SIZE_BYTES;

    return MemoryPageSetMemory(getMemoryPageByIndex(handle->data, page_number), byte_number, input);
}

b8 freeMemory(MemoryManager* const memory_manager, MemoryHandle* const handle) {
    if (handle->data == NULL) {
        return false;
    }

    MemoryPage* current_page = handle->data;
    while (current_page != NULL) {
        MemoryPage* new_page = current_page->next;
        current_page->next = NULL;
        memory_manager->pages_free[getMemoryPageIndex(current_page)] = true;
        current_page = new_page;
    }
    handle->data = NULL;
    return true;
}