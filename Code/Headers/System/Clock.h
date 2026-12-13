#include "Utils/General/Types.h"

#ifndef CLOCK

void initClock();
u32 getCurrentTime();
u32 timeDifference(u32 start, u32 end);

#define CLOCK
#endif