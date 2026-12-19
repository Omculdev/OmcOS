#include <stdint.h>
#include "Utils/General/Types.h"

extern u32 _estack;
extern u32 _sidata;
extern u32 _sdata;
extern u32 _edata;
extern u32 _sbss;
extern u32 _ebss;

int main(void);

void Reset_Handler(void) {
    u32 *src = &_sidata;
    u32 *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    main();


    while (1);
}

void Default_Handler(void) {
    while (1);
}

__attribute__((section(".isr_vector")))
const u32 vector_table[] = {
    (u32)&_estack,        
    (u32)Reset_Handler,    
    (u32)Default_Handler,  
    (u32)Default_Handler   
};