#include "Utils/General/Types.h"

#ifndef BITUTILS

#define GET_BIT_VALUE_RAW(address, bit) (((*(volatile u32*)(address)) >> bit) & (u32)(1))
#define GET_BIT_VALUE(address, bit) ((address >> bit) & (u32)(1))

#define BITUTILS
#endif