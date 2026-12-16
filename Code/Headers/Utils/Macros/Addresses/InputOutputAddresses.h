#include "Utils/General/Types.h"

#ifndef INPUTOUTPUTADDRESSES

#define CLOCK_CONTROL_ENABLE_IO (*(volatile u32*)(0x40023830))

#define GENERAL_PURPOSE_IO_A (*(volatile u32*)(0x40020000))
#define GENERAL_PURPOSE_IO_A_PULL_UP_PULL_DOWN (*(volatile u32*)(0x4002000C))
#define GENERAL_PURPOSE_IO_A_DATA_REGISTER (*(volatile u32*)(0x40020010))

#define GENERAL_PURPOSE_IO_B (*(volatile u32*)(0x40020400))

#define GENERAL_PURPOSE_IO_C (*(volatile u32*)(0x40020800))
#define PORT_C_BIT_SET_RESET (*(volatile u32*)(0x40020818))
#define GENERAL_PURPOSE_IO_C_DATA_REGISTER (*(volatile u32*)(0x40020814))

#define GENERAL_PURPOSE_IO_D (*(volatile u32*)(0x40020C00))

#define GENERAL_PURPOSE_IO_E (*(volatile u32*)(0x40021000))

#define GENERAL_PURPOSE_IO_H (*(volatile u32*)(0x40021C00))

#define INPUTOUTPUTADDRESSES
#endif