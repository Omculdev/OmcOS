#include "StandartLibrary/General/Math.h"
#include "Utils/General/Types.h"

f32 power(f32 base, f32 exponent) {
    f32 number = 1;
    if (exponent == (u32)(exponent)) {
        for (u32 index = 0; index < exponent; index++) {
            number *= base; 
        }
    }
    else {
        // do later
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

