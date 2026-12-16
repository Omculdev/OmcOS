#include "StandartLibrary/InputOutput/StandartInput.h"
#include "Drivers/Key.h"
#include "Utils/Macros/InputOutput/InputOutputConstants.h"
#include <stdbool.h>

void InputDataInit(InputData* const input_data) {
    input_data->key_pressed_previous = false;
    input_data->key_pressed_current = false;
    TimerInit(&input_data->input_timer, false);
    TimerInit(&input_data->poll_timer, true);
}

void pollKey(InputData* const input_data) {
    if (TimerGetElapsedTimeMilliseconds(&input_data->poll_timer) > POLL_KEY_PAUSE_MILLISECONDS) {
        input_data->key_pressed_previous = input_data->key_pressed_current;
        input_data->key_pressed_current = isKeyPressed();
        TimerReset(&input_data->poll_timer, true);
    }
}

b8 keyPressed(const InputData* const input_data) {
    return !input_data->key_pressed_previous && input_data->key_pressed_current; 
}

b8 keyReleased(const InputData* const input_data) {
    return input_data->key_pressed_previous && !input_data->key_pressed_current;
}

b8 keyHeld(const InputData* const input_data) {
    return input_data->key_pressed_previous && input_data->key_pressed_current;
}