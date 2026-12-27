#include "StandartLibrary/General/Containers/DynamicArray.h"
#include "StandartLibrary/General/Memory/MemoryAccess.h"
#include <stdbool.h>


b8 DynamicArrayInit(MemoryManager* const memory_manager, DynamicArray* dynamic_array, u32 element_size) {
    dynamic_array->capacity = 2;
    dynamic_array->size = 0;
    dynamic_array->element_size = element_size;
    dynamic_array->handle = allocateMemory(memory_manager, dynamic_array->capacity * dynamic_array->element_size);

    return MemoryHandleIsValid(&dynamic_array->handle);
}

b8 DynamicArrayDestroy(MemoryManager* const memory_manager, DynamicArray* const dynamic_array) {
    dynamic_array->capacity = 0;
    dynamic_array->size = 0;
    dynamic_array->element_size = 0;

    if (!freeMemory(memory_manager, dynamic_array->handle)) {
        return false;
    }

    return true;
}

b8 DynamicArrayReserve(MemoryManager* const memory_manager,DynamicArray* const dynamic_array, u32 element_amount) {
    if (element_amount <= dynamic_array->capacity) {
        return true;
    }

    MemoryHandle new_memory_handle = allocateMemory(memory_manager, element_amount * dynamic_array->element_size);

    if (!MemoryHandleIsValid(&new_memory_handle)) {
        return false;
    }

    if (dynamic_array->size > 0) {
        if (!memoryAccessCopy(&dynamic_array->handle, &new_memory_handle, 0, 0,  dynamic_array->size * dynamic_array->element_size)) {
            freeMemory(memory_manager, &new_memory_handle);
            return false;
        }
    }

    if (!freeMemory(memory_manager, &dynamic_array->handle)) {
        return false;
    }

    dynamic_array->capacity = element_amount;
    dynamic_array->handle = new_memory_handle;

    return true;
}

b8 DynamicArrayAppend(MemoryManager* const memory_manager, DynamicArray* const dynamic_array, void* const element) {
    u32 new_size = dynamic_array->size+1;

    if (new_size > dynamic_array->capacity) {
        u32 new_capacity = dynamic_array->capacity * 2;
        if (!DynamicArrayReserve(memory_manager, dynamic_array, new_capacity)) {
            return false;
        }
    }
    if (!memoryAccessWrite(dynamic_array->handle, element, dynamic_array->size*dynamic_array->element_size, dynamic_array->element_size)) {
        return false;
    }
    dynamic_array->size = new_size;

    return true;
}

b8 DynamicArrayGet(DynamicArray* const dynamic_array, u32 index, void* output) {
    if (index >= dynamic_array->size) {
        return false;
    }    

    byte* output_pointer = (byte*)(output);
    if (!memoryAccessRead(dynamic_array->handle, output, index * dynamic_array->element_size, dynamic_array->element_size)) {
        return false;
    }

    return true;
}

b8 DynamicArrayClear(DynamicArray* const dynamic_array) {
    dynamic_array->size = 0;
}

b8 DynamicArrayIsEmpty(DynamicArray* const dynamic_array) {
    return dynamic_array->size == 0;
}