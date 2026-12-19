#include "Drivers/Clock.h"
#include "Utils/Macros/Addresses/ClockAddresses.h"
#include "Utils/Macros/Addresses/GeneralAddresses.h"
#include "StandartLibrary/General/Containers/BitField.h"
#include "Utils/Macros/General/BitUtils.h"

static void enableHighPrecisionResonator() {
    BitField enable_high_precision_resonator_bitfield;
    BitFieldInit(&enable_high_precision_resonator_bitfield);
    BitFieldSetBitTrue(&enable_high_precision_resonator_bitfield, 16); // 16 bit enables the resonator

    RESET_AND_CLOCK_CONTROL_GENERAL |= enable_high_precision_resonator_bitfield.field;

    while (GET_BIT_VALUE(RESET_AND_CLOCK_CONTROL_GENERAL, 17)) {} // 17th bit - is resonator enabled?
}

static void startClockingHighPrecisionResonator() {
    BitField clocking_source_high_precision_resonator; 
    BitFieldInit(&clocking_source_high_precision_resonator);
    BitFieldSetBitTrue(&clocking_source_high_precision_resonator, 0); // 0th bit is clocking for resonator

    SYSTEM_BUS_CONFIGURATION_REGISTRY |= clocking_source_high_precision_resonator.field;
} 

static void startTimer2PortClocking() {
    BitField timer2_port_clocking_bitfield;
    BitFieldInit(&timer2_port_clocking_bitfield);
    BitFieldSetBitTrue(&timer2_port_clocking_bitfield, 0); // 0th bit is timer 2

    CLOCK_CONTROL_ENABLE_TIME |= timer2_port_clocking_bitfield.field;
}

static void setUpFrequencyPrescaler() {
    TIMER2_PRESCALER = 24999; // 25'000'000 / (24999+1) = 1000 ticks/sec

    BitField timer2_update_prescaler_event_bitfield;
    BitFieldInit(&timer2_update_prescaler_event_bitfield);
    BitFieldSetBitTrue(&timer2_update_prescaler_event_bitfield, 0); // 0th bit is "handle event that is currently pending"

    TIMER2_EVENT_GENERATION |=  timer2_update_prescaler_event_bitfield.field;
}

static void enableTimer2() {
    BitField timer2_enable_counter_bitfield;
    BitFieldInit(&timer2_enable_counter_bitfield);
    BitFieldSetBitTrue(&timer2_enable_counter_bitfield, 0); // 0th bit enables timer2

    TIMER2_CONTROL_REGISTRY |= timer2_enable_counter_bitfield.field;
}

void initClock() {
    enableHighPrecisionResonator();
    startClockingHighPrecisionResonator();
    startTimer2PortClocking(); 
    setUpFrequencyPrescaler();
    enableTimer2();
}

u32 getCurrentTime() {
    return TIMER2_COUNT;
}

u32 timeDifference(u32 start, u32 end) {
    return end-start;
}