#include "StandartLibrary/General/Timer.h"
#include "Utils/General/Types.h"
#include "Drivers/Clock.h"
#include <stdbool.h>

void TimerInit(Timer* const timer, b8 start) {
    timer->last_elapsed_time = 0;
    timer->last_start = getCurrentTime();
    timer->is_enabled = start;
}

void TimerReset(Timer* const timer, b8 start) {
    timer->last_elapsed_time = 0;
    timer->last_start = getCurrentTime();
    timer->is_enabled = start;
}

b8 TimerStart(Timer* const timer) {


    if (timer->is_enabled) {
        return false;
    }
    timer->is_enabled = true;
    timer->last_start = getCurrentTime() - timer->last_start;
    return true;
}

b8 TimerStop(Timer* const timer) {
    if (!timer->is_enabled) {
        return false;
    }

    timer->last_elapsed_time = getCurrentTime() - timer->last_start;
    timer->is_enabled = false;
    return true;
}

u32 TimerGetElapsedTimeMilliseconds(Timer* const timer) {
    if (!timer->is_enabled) {
        return timer->last_elapsed_time;
    }

    timer->last_elapsed_time = getCurrentTime() - timer->last_start;
    return timer->last_elapsed_time;
}

u32 TimerGetElapsedTimeSeconds(Timer* const timer) {
    return TimerGetElapsedTimeMilliseconds(timer) / (u32)(1000);
}