#include "Utils/General/Types.h"

#ifndef MEMORYCONSTANTS

extern u32 _ebss;
extern u32 _estack;
extern u32 _Min_Stack_Size;

#define MEMORY_PAGE_SIZE_BYTES ((u32)(256-12))
#define MEMORY_PAGE_REAL_SIZE_BYTES ((u32)(256))
#define MEMORY_PAGE_METADATA_SIZE_BYTES ((u32)(12))
#define STACK_SIZE_BYTES ((u32)(_Min_Stack_Size))

#define RAM_START ((volatile u32*)(0x20000000))
#define RAM_END ((volatile u32*)(0x20020000))
#define HEAP_START ((volatile u32*)(&_ebss))
#define HEAP_END ((volatile u32*)((byte*)(&_estack) - STACK_SIZE_BYTES))

#define MEMORY_PAGE_AMOUNT ((u32)(256))

#define MEMORYCONSTANTS
#endif