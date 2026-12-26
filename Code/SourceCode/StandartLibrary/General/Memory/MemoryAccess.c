#include "StandartLibrary/General/Memory/MemoryAccess.h"
#include <stddef.h>
#include <stdbool.h>

b8 memoryAccessRead(const MemoryHandle* const memory_handle, void* const output_buffer, u32 start_byte, u32 size) {
    byte* const output_data = (byte*)(output_buffer);

    for (u32 byte_index = 0; byte_index < size; byte_index++) {
        if (!readMemory(memory_handle, start_byte + byte_index, output_data + byte_index)) {
            return false;
        }
    }

    return true;
}

b8 memoryAccessWrite(const MemoryHandle* const memory_handle, void* const input_buffer, u32 start_byte, u32 size) {
    byte* const input_data = (byte*)(input_buffer);

    for (u32 byte_index = 0; byte_index < size; byte_index++) {
        if (!writeMemory(memory_handle, start_byte + byte_index, input_data[byte_index])) {
            return false;
        }
    }

    return true;
}

b8 memoryAccessCopy(const MemoryHandle* const source, const MemoryHandle* const destination, u32 source_start_byte, u32 destination_start_byte, u32 size) {
    byte copy_buffer = 0;

    for (u32 byte_index = 0; byte_index < size; byte_index++) {
        if (!readMemory(source, source_start_byte+byte_index, &copy_buffer)) {
            return false;
        }

        if (!writeMemory(destination, destination_start_byte + byte_index, copy_buffer)) {
            return false;
        }
    }

    return true;
}