#include "StandartLibrary/General/Math.h"
#include "Utils/General/Types.h"

i32 power(i32 base, u32 exponent) {
    i32 number = 1;

    for (u32 index = 0; index < exponent; index++) {
        number *= base; 
    }

    return number;
}

u32 factorial(u32 n) {
    u32 number = 1;

    for (u32 index = 1; index < n + 1; index++) {
        number *= index;
    }

    return number;
}