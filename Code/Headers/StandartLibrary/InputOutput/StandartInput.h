#include "Utils/General/Types.h"
#include "StandartLibrary/General/Timer.h"
#include "StandartLibrary/General/Containers/BitField.h"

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

string readInput(InputData* const input_data, b8 enable_prefix, b8 enable_postfix); 

#define STANDARTINPUT
#endif
