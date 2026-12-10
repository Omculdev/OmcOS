#include "StandartLibrary/Memory.h"
#include "Utils/General/Types.h"
#include "Utils/Macros/Addresses.h"

void memcpy(void* source, void* destination, usize amount) {
    byte* source_ptr = (byte*)(source);
    byte* destination_ptr = (byte*)(destination);
    for (usize index = 0; index < amount; index++) {
        destination_ptr[index] = source_ptr[index];
    }
}