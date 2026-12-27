#include "Utils/General/Types.h"
#include "StandartLibrary/General/Math.h"
#include "StandartLibrary/General/Containers/BitField.h"
#include <stdbool.h>

void BitFieldInit(BitField* const bitfield) {
    bitfield->field = 0;
}

b8 BitFieldSetBitTrue(BitField* const bitfield, u8 bit) {
    if (bit > 31) {
        return false;
    }

    bitfield->field = bitfield->field | ((u32)(1) << bit);  
    return true;
}

b8 BitFieldSetBitFalse(BitField* const bitfield, u8 bit) {
    if (bit > 31) {
        return false;
    }

    bitfield->field = bitfield->field & (~((u32)(1) << bit));
    return true;
}

void BitFieldResetBits(BitField* const bitfield) {
    bitfield->field = 0;
}

u8 BitFieldGetBitValue(const BitField* const bitfield, u8 bit) {
    if (bit > 31) {
        return 0;
    }

    return (bitfield->field >> bit) & (u32)(1);
}

void BitFieldIncrement(BitField* const bitfield) {
    bitfield->field++;
}

void BitFieldAdd(BitField* const bitfield, u32 number) {
    bitfield->field += number;
}

u32 BitFieldGetValue(const BitField* const bitfield, u8 bit_start, u8 bit_end) {
    BitField new_bitfield;
    BitFieldInit(&new_bitfield);

    u32 new_bitfield_counter = 0;

    for (u32 bit = bit_start; bit <= bit_end; bit++) {
        if (BitFieldGetBitValue(bitfield, bit) == 1) {
            BitFieldSetBitTrue(&new_bitfield, new_bitfield_counter);
        }

        new_bitfield_counter++;
    }

    return new_bitfield.field;
}