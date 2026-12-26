#include "StandartLibrary/General/Memory/MemoryHandle.h"
#include "Utils/General/Types.h"

#ifndef DYNAMICARRAY

typedef struct {
    MemoryHandle handle;
    u32 element_size;
    u32 size;
    u32 capacity;
} DynamicArray;

b8 DynamicArrayInit(MemoryManager* const memory_manager, DynamicArray* const dynamic_array, u32 element_size);
b8 DynamicArrayDestroy(MemoryManager* const memory_manager, DynamicArray* const dynamic_array);

b8 DynamicArrayReserve(MemoryManager* const memory_manager,DynamicArray* const dynamic_array, u32 element_amount);
b8 DynamicArrayAppend(MemoryManager* const memory_manager,DynamicArray* const dynamic_array, void* const element);
b8 DynamicArrayGet(DynamicArray* const dynamic_array, u32 index, void* const output);
b8 DynamicArrayClear(DynamicArray* const dynamic_array);
b8 DynamicArrayIsEmpty(DynamicArray* const dynamic_array);

#define DYNAMICARRAY
#endif