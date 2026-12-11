#include "Utils/General/Types.h"

#ifndef GENERALADDRESSES

#define RESET_AND_CLOCK_CONTROL_GENERAL (*(volatile u32*)(0x40023800))
#define SYSTEM_BUS_CONFIGURATION_REGISTRY (*(volatile u32*)(0x40023808))

#define GENERALADDRESSES
#endif