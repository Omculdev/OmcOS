#include "Utils/General/Types.h"
#include "StandartLibrary/General/Timer.h"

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

string readInput(InputData* const input_data); // reads an input string starting with MORSE_INPUT_START and ending with MORSE_INPUT_END_OF_WORK, otherwise NULL

#define STANDARTINPUT
#endif
