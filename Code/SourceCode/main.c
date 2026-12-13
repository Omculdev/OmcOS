#include <stdint.h>
#include "Utils/General/Types.h"
#include "StandartLibrary/BitField.h"
#include "Utils/Macros/Addresses/GeneralAddresses.h"
#include "Utils/Macros/Addresses/InputOutputAddresses.h"
#include "System/Clock.h"
#include "System/LED.h"
#include "StandartLibrary/Timer.h"
#include <stdbool.h>

int main(void) {
    initClock();
    initLED();
    Timer testtimer;
    TimerInit(&testtimer, true);

    while (1) {
        if (TimerGetElapsedTimeMilliseconds(&testtimer) > 100) {
            if (isEnabledLED()) {
                disableLED();
                TimerReset(&testtimer, true);
            }
            else {
                enableLED();
                TimerReset(&testtimer, true);
            }
        } 
    }

    while (1) {};

    return 0;
    
}