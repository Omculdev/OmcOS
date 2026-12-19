#include "Drivers/LED.h"
#include "Utils/Macros/Addresses/InputOutputAddresses.h"
#include "Utils/Macros/Addresses/GeneralAddresses.h"
#include "Utils/Macros/General/BitUtils.h"
#include "Utils/General/Types.h"
#include "StandartLibrary/General/Containers/BitField.h"
#include <stdbool.h>

static void startPortClokingC() {
    BitField port_c_cloking_bitfield;
    BitFieldInit(&port_c_cloking_bitfield);
    BitFieldSetBitTrue(&port_c_cloking_bitfield, 2); // 0th bit is port A, 1st bit is port B, 2nd bit is port C

    CLOCK_CONTROL_ENABLE_IO |= port_c_cloking_bitfield.field;
}

static void setC13ToGeneralPurposeOutputMode() {
    BitField c13_general_purpose_output_mode_bitfield;
    BitFieldInit(&c13_general_purpose_output_mode_bitfield);
    BitFieldSetBitTrue(&c13_general_purpose_output_mode_bitfield, 26); // 13th pin, 2 bits for each pin, 10 - "standart output"

    GENERAL_PURPOSE_IO_C |= c13_general_purpose_output_mode_bitfield.field;
}   

void initLED() {
    startPortClokingC();
    setC13ToGeneralPurposeOutputMode();
    disableLED();
}

b8 enableLED() {
    if (isEnabledLED()) {
        return false;
    }

    BitField led_control_bitfield;
    BitFieldInit(&led_control_bitfield);
    BitFieldSetBitTrue(&led_control_bitfield, 29); // 13th pin and second half is logical 0 IS INVERSED!!!!

    PORT_C_BIT_SET_RESET = led_control_bitfield.field; // atomic copy not |=

    return true;
}

b8 disableLED() {
    if (!isEnabledLED()) {
        return false;
    }

    BitField led_control_bitfield;
    BitFieldInit(&led_control_bitfield);
    BitFieldSetBitTrue(&led_control_bitfield, 13); // 13th pin and first half is logical 1 IS INVERSED!!!!

    PORT_C_BIT_SET_RESET = led_control_bitfield.field; // atomic copy not |= 

    return true;
}

b8 isEnabledLED() {
    return (b8)(!GET_BIT_VALUE(GENERAL_PURPOSE_IO_C_DATA_REGISTER, 13)); // 29th pin IS INVERSED!!!!
}