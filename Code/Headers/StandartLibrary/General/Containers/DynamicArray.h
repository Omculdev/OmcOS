#include "StandartLibrary/General/Memory/MemoryHandle.h"
#include "StandartLibrary/General/Memory/MemoryManager.h"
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
b8 DynamicArrayIsValid(DynamicArray* const dynamic_array);

b8 DynamicArrayReserve(MemoryManager* const memory_manager, DynamicArray* const dynamic_array, u32 element_amount);
b8 DynamicArrayAppend(MemoryManager* const memory_manager, DynamicArray* const dynamic_array, void* const element);
b8 DynamicArrayGet(DynamicArray* const dynamic_array, u32 index, void* const output);

b8 DynamicArrayClear(DynamicArray* const dynamic_array);
b8 DynamicArrayIsEmpty(const DynamicArray* const dynamic_array);
b8 DynamicArrayToString(const DynamicArray* const dynamic_array, string const output_string, u32 max_output_size, u32 start_index, u32 size);
b8 DynamicArrayCopy(MemoryManager* const memory_manager, const DynamicArray* const source, DynamicArray* const destination, u32 source_start_index, u32 destination_start_index, u32 size);

#define DYNAMICARRAY
#endif