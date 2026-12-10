#include <stdint.h>
#include "Utils/General/Types.h"
#include "StandartLibrary/BitField.h"
#include "Utils/Macros/AddressesAccess.h"

int main(void) {
    BitField clocking_bitfield;
    BitFieldInit(&clocking_bitfield);
    BitFieldSetBitTrue(&clocking_bitfield, 2);

    RESET_AND_CLOCK_CONTROL_ACCESS |= clocking_bitfield.field;

    BitField c_port_bitfield;
    BitFieldInit(&c_port_bitfield);
    BitFieldSetBitTrue(&c_port_bitfield, 26);

    GENERAL_PURPOSE_IO_C_ACESS |= c_port_bitfield.field;

    while (1) {};

    return 0;
    
}