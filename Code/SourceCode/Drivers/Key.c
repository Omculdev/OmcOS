#include "Drivers/Key.h"
#include "Utils/Macros/Addresses/InputOutputAddresses.h"
#include "StandartLibrary/General/Containers/BitField.h"    
#include "Utils/Macros/General/BitUtils.h"

static void startPortClocking() {
    BitField port_a_clocking_bitfield;
    BitFieldInit(&port_a_clocking_bitfield);
    BitFieldSetBitTrue(&port_a_clocking_bitfield, 0); // A - 0, B - 1, C -2

    CLOCK_CONTROL_ENABLE_IO |= port_a_clocking_bitfield.field;
}

static void setA0ToGeneralPurposeInputMode() {
    BitField a0_general_purpose_input_mode_bitfield;
    BitFieldInit(&a0_general_purpose_input_mode_bitfield); // 2 pins each, port 0; 00 is general input, init already zeroes all bits

    GENERAL_PURPOSE_IO_A |= a0_general_purpose_input_mode_bitfield.field;
}

static void enableA0PullUp() {
    BitField a0_pull_up_bitfield;
    BitFieldInit(&a0_pull_up_bitfield);
    BitFieldSetBitTrue(&a0_pull_up_bitfield, 0); // 01 is pull up for steady voltage

    GENERAL_PURPOSE_IO_A_PULL_UP_PULL_DOWN |= a0_pull_up_bitfield.field;
}

void initKey() {
    startPortClocking();
    setA0ToGeneralPurposeInputMode();
    enableA0PullUp();
}

b8 isKeyPressed() {
    return (b8)(!GET_BIT_VALUE(GENERAL_PURPOSE_IO_A_DATA_REGISTER, 0)); // 0 is pressed 1 is lifted
}

b8 isKeyReleased() {
    return (b8)(!GET_BIT_VALUE(GENERAL_PURPOSE_IO_A_DATA_REGISTER, 0)); // higher
}