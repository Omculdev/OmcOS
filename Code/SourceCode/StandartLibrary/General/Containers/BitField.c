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