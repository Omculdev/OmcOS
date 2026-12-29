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
#include "StandartLibrary/General/Memory/MemoryManager.h"
#include "StandartLibrary/InputOutput/StandartInput.h"

int main(void) {
    initClock(); // for sl
    initLED(); // for sl
    initKey(); // for sl
    MemoryManager mem;
    MemoryManagerInitMemory(&mem);

    InputData input_data;
    InputDataInit(&input_data);

    OutputData data;
    OutputDataInit(&data);

    c8 arr[100];
    while (1) {
        if (!readInput(&mem, &input_data, arr, 100)) {
            LEDPrint(&data, "FAIL");
        }
        else {
            LEDPrint(&data, "TTTTTT TTTTT");
        }
    }

    while (1) {};

    return 0;
    
}