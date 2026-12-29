#include "Utils/General/Types.h"
#include "StandartLibrary/General/Timer.h"
#include "StandartLibrary/General/Containers/BitField.h"
#include "StandartLibrary/General/Memory/MemoryManager.h"

#ifndef STANDARTINPUT 

typedef struct {
    b8 key_pressed_previous;
    b8 key_pressed_current;
    Timer poll_timer;
    Timer input_timer;
} InputData;

void InputDataInit(InputData* const input_data);

void pollKey(InputData* const input_data);

b8 keyPressed(const InputData* const input_data);
b8 keyReleased(const InputData* const input_data);
b8 keyHeld(const InputData* const input_data);

b8 readInput(MemoryManager* const memory_manager, InputData* const input_data, string const output_string, u32 max_output_size); 

#define STANDARTINPUT
#endif
