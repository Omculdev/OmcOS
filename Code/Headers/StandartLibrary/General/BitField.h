#include "Utils/General/Types.h"
#include "StandartLibrary/General/Math.h"

#ifndef BITFIELD

typedef struct {
    u32 field;
} BitField;

void BitFieldInit(BitField* const bitfield);

b8 BitFieldSetBitTrue(BitField* const bitfield, u8 bit);

b8 BitFieldSetBitFalse(BitField* const bitfield, u8 bit);

void BitFieldResetBits(BitField* const bitfield);

u8 BitFieldGetBitValue(const BitField* const bitfield, u8 bit);

#define BITFIELD
#endif