#include "Utils/General/Types.h"

#ifndef TIMER

typedef struct {
    u32 last_start;
    u32 last_elapsed_time;
    b8 is_enabled;
} Timer;

void TimerInit(Timer* const timer, b8 start);
void TimerReset(Timer* const timer, b8 start);

b8 TimerStart(Timer* const timer);
b8 TimerStop(Timer* const timer);

u32 TimerGetElapsedTimeMilliseconds(Timer* const timer);
u32 TimerGetElapsedTimeSeconds(Timer* const timer);

#define TIMER
#endif