#include <stdint.h>
#include "Utils/General/Types.h"
#include "StandartLibrary/General/BitField.h"
#include "Utils/Macros/Addresses/GeneralAddresses.h"
#include "Utils/Macros/Addresses/InputOutputAddresses.h"
#include "System/Clock.h"
#include "System/LED.h"
#include "StandartLibrary/General/Timer.h"
#include <stdbool.h>
#include "StandartLibrary/InputOutput/StandartOutput.h"

int main(void) {
    initClock(); // for sl
    initLED(); // for sl
    Timer testtimer;
    TimerInit(&testtimer, true);

    OutputData data;
    initOutputData(&data);

    while (1) {
        if (TimerGetElapsedTimeMilliseconds(&testtimer) > 1000) {
            LEDPrint(&data, "HELLO WORLD");
            break;
        } 
    }

    while (1) {};

    return 0;
    
}