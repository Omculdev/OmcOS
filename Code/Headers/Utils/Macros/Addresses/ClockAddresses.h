#include "Utils/General/Types.h"

#ifndef CLOCKADDRESSES

#define CLOCK_CONTROL_ENABLE_TIME  (*(volatile u32*)(0x40023840))

#define TIMER2_PRESCALER (*(volatile u32*)(0x40000028))
#define TIMER2_EVENT_GENERATION (*(volatile u32*)(0x40000014))
#define TIMER2_CONTROL_REGISTRY (*(volatile u32*)(0x40000000))
#define TIMER2_COUNT (*(volatile u32*)(0x40000024))

#define CLOCKADDRESSES
#endif