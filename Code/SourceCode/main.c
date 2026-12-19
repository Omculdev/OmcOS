#include <stdint.h>
#include "Utils/General/Types.h"
#include "StandartLibrary/General/Containers/BitField.h"
#include "Utils/Macros/Addresses/GeneralAddresses.h"
#include "Utils/Macros/Addresses/InputOutputAddresses.h"
#include "Drivers/Clock.h"
#include "Drivers/LED.h"
#include "StandartLibrary/General/Timer.h"
#include <stdbool.h>
#include "StandartLibrary/InputOutput/StandartOutput.h"
#include "Drivers/Key.h"
#include "StandartLibrary/InputOutput/StandartInput.h"

int main(void) {
    initClock(); // for sl
    initLED(); // for sl
    initKey(); // for sl

    InputData input_data;
    InputDataInit(&input_data);

    OutputData data;
    OutputDataInit(&data);

    while (1) {
        pollKey(&input_data);
        if (keyHeld(&input_data)) {
            enableLED();
        }
        if (keyReleased(&input_data)) {
            disableLED();
        }
    }

    while (1) {};

    return 0;
    
}