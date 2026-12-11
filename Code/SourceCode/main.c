#include <stdint.h>
#include "Utils/General/Types.h"
#include "StandartLibrary/BitField.h"
#include "Utils/Macros/Addresses/GeneralAddresses.h"
#include "Utils/Macros/Addresses/InputOutputAddresses.h"
#include "System/Clock.h"
#include <stdbool.h>

int main(void) {
    enableClock();

    BitField clocking_bitfield;
    BitFieldInit(&clocking_bitfield);
    BitFieldSetBitTrue(&clocking_bitfield, 2); // 0 - A, 1 - B, 2 - C

    CLOCK_CONTROL_ENABLE_IO |= clocking_bitfield.field;
    (void)CLOCK_CONTROL_ENABLE_IO; // read nothing

    BitField c_port_bitfield;
    BitFieldInit(&c_port_bitfield);
    BitFieldSetBitTrue(&c_port_bitfield, 26); // 27 - 0, 26 - 1 because 13th pin

    GENERAL_PURPOSE_IO_C |= c_port_bitfield.field;

    b8 led_on = false;
    u32 last_time = 0;

    while (1) {
        if (timeDifference(last_time, getCurrentTime()) > 500) {
            last_time = getCurrentTime();

            BitField led_bitfield;
            BitFieldInit(&led_bitfield);

            if (led_on) {
                BitFieldSetBitTrue(&led_bitfield, 13);
                led_on = false;
            }
            else {
                BitFieldSetBitTrue(&led_bitfield, 29);
                led_on = true;
            }

            PORT_C_BIT_SET_RESET = led_bitfield.field;
        }
    }

    while (1) {};

    return 0;
    
}