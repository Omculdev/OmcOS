#include "Utils/Macros/Addresses.h"
#include "Utils/General/Types.h"

#ifndef ADDRESSESACCESS

#define RESET_AND_CLOCK_CONTROL_ACCESS (*(volatile u32*)(RESET_AND_CLOCK_CONTROL))
#define GENERAL_PURPOSE_IO_A_ACESS (*(volatile u32*)(GENERAL_PURPOSE_IO_A))
#define GENERAL_PURPOSE_IO_B_ACESS (*(volatile u32*)(GENERAL_PURPOSE_IO_B))
#define GENERAL_PURPOSE_IO_C_ACESS (*(volatile u32*)(GENERAL_PURPOSE_IO_C))
#define GENERAL_PURPOSE_IO_D_ACESS (*(volatile u32*)(GENERAL_PURPOSE_IO_D))
#define GENERAL_PURPOSE_IO_E_ACESS (*(volatile u32*)(GENERAL_PURPOSE_IO_E))
#define GENERAL_PURPOSE_IO_H_ACESS (*(volatile u32*)(GENERAL_PURPOSE_IO_H))

#define ADDRESSESACCESS
#endif