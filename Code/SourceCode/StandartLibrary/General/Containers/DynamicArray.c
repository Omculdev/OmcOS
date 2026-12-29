#include "StandartLibrary/General/Containers/DynamicArray.h"
#include "StandartLibrary/General/Memory/MemoryAccess.h"
#include <stdbool.h>
#include "Utils/Macros/General/UtilityMacros.h"
#include "Utils/Macros/InputOutput/MorseCode.h"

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

    if (!freeMemory(memory_manager, &dynamic_array->handle)) {
        return false;
    }

    return true;
}

b8 DynamicArrayIsValid(DynamicArray* const dynamic_array) {
    return dynamic_array->element_size != 0;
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
    if (!memoryAccessWrite(&dynamic_array->handle, element, dynamic_array->size*dynamic_array->element_size, dynamic_array->element_size)) {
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
    if (!memoryAccessRead(&dynamic_array->handle, output, index * dynamic_array->element_size, dynamic_array->element_size)) {
        return false;
    }

    return true;
}

b8 DynamicArrayClear(DynamicArray* const dynamic_array) {
    dynamic_array->size = 0;
    return true;
}

b8 DynamicArrayIsEmpty(const DynamicArray* const dynamic_array) {
    return dynamic_array->size == 0;
}

static b8 isSpecialSymbol(c8 symbol) {
    return symbol == MORSE_INPUT_START_SYMBOL ||
    symbol == MORSE_INPUT_END_OF_MESSAGE_SYMBOL ||
    symbol == MORSE_INPUT_END_OF_WORK_SYMBOL || 
    symbol == MORSE_INPUT_READY_TO_LISTEN_SYMBOL || 
    symbol == MORSE_INPUT_ERROR_SYMBOL;
}

b8 DynamicArrayToString(const DynamicArray* const dynamic_array, string const output_string, u32 max_output_size, u32 start_index, u32 size) {
    if (dynamic_array->element_size != 1) { // must be an array of chars
        return false;
    }

    u32 current_output_byte_index = 0;
    byte output_byte = INVALID_SYMBOL;

    if (start_index + size > dynamic_array->size) {
        return false;
    }

    if (max_output_size <= size) {
        return false;
    }

    for (u32 byte_index = start_index; byte_index < start_index + size; byte_index++) {
        if (!memoryAccessRead(&dynamic_array->handle, &output_byte, byte_index, 1)) {
            return false;
        }
        
        if (isSpecialSymbol(output_byte)) {
            output_string[0] = output_byte;
            current_output_byte_index++;
            break;
        }
        else {
            output_string[current_output_byte_index] = output_byte; 
            output_byte = INVALID_SYMBOL;
            current_output_byte_index++;
        }
    }

    output_string[current_output_byte_index] = '\0';

    return true;
}

b8 DynamicArrayCopy(MemoryManager* const memory_manager, const DynamicArray* const source, DynamicArray* const destination, u32 source_start_index, u32 destination_start_index, u32 size) {
    if (source->element_size != destination->element_size) {
        return false;
    }

    if (source_start_index + size > source->size) {
        return false;
    }

    if (destination->size < destination_start_index) {
        return false;
    }

    if (destination_start_index + size > destination->size) {
        if (!DynamicArrayReserve(memory_manager, destination, destination_start_index + size)) {
            return false;
        }
        destination->size = destination_start_index + size; 
    }

    if (!memoryAccessCopy(&source->handle, &destination->handle, source_start_index * source->element_size, destination_start_index * destination->element_size, size * source->element_size)) {
        return false;
    }

    return true;
}