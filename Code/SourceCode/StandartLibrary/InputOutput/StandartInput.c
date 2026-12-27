#include "StandartLibrary/InputOutput/StandartInput.h"
#include "Drivers/Key.h"
#include "Utils/Macros/InputOutput/InputOutputConstants.h"
#include <stdbool.h>
#include "Utils/Enums/MorseSymbols.h"
#include "Utils/Macros/InputOutput/MorseCode.h"
#include "Utils/Macros/General/UtilityMacros.h"
#include "StandartLibrary/InputOutput/MorseToASCII.h"
#include "StandartLibrary/General/Containers/DynamicArray.h"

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

static BitField readInputRaw(InputData* const input_data) {
    BitField input_field;
    BitFieldInit(&input_field); 
    b8 key_held = keyHeld(input_data);

    TimerReset(&input_data->input_timer, true);

    if (key_held) {
        BitFieldSetBitTrue(&input_field, 31);
    }

    if (key_held) {
        while (keyHeld(input_data)) {}
    }
    else {
        while (!keyHeld(input_data)) {}
    }

    u32 interaction_time_milliseconds = TimerGetElapsedTimeMilliseconds(&input_data->input_timer);
    if (interaction_time_milliseconds > (2 << 30)) {
        interaction_time_milliseconds = 2 << 30;
    }

    BitFieldAdd(&input_field, interaction_time_milliseconds);

    return input_field;
}

static c8 parseInputRaw(const BitField* const raw_input_bitfield) {
    u32 interaction_time_milliseconds = BitFieldGetValue(raw_input_bitfield, 0, 30);
    b8 key_was_being_pressed = BitFieldGetBitValue(raw_input_bitfield, 31);

    if (key_was_being_pressed) {
       if (interaction_time_milliseconds >= 0 && interaction_time_milliseconds <= (DOT_TIME_MILLISECONDS + DASH_TIME_MILLISECONDS)/2) {
            return DOT;
       }
       else if (interaction_time_milliseconds > (DOT_TIME_MILLISECONDS + DASH_TIME_MILLISECONDS)/2 && interaction_time_milliseconds <= (DASH_TIME_MILLISECONDS*2)) {
            return DASH;
       }
       else {
            return INVALID_SYMBOL;
       }
    }
    else {
        if (interaction_time_milliseconds >= 0 && interaction_time_milliseconds <= (INTRA_CHARACTER_PAUSE_TIME_MILLISECONDS + LETTER_PAUSE_TIME_MILLISECONDS)/2) {
            return INTRA_CHARACTER_GAP;
        }
        else if (interaction_time_milliseconds > (INTRA_CHARACTER_PAUSE_TIME_MILLISECONDS + LETTER_PAUSE_TIME_MILLISECONDS)/2 && interaction_time_milliseconds <= (LETTER_PAUSE_TIME_MILLISECONDS*2)) {
            return LETTER_GAP;
        }
        else {
            return WORD_GAP;
        }
    }

    return INVALID_SYMBOL;
}

static c8 readCharacterInput(InputData* const input_data) {
    c8 input_symbols_acquired[MAX_MORSE_CODE_MESSAGE_LENGTH] = {0};

    BitField raw_input_field;
    BitFieldInit(&raw_input_field);

    u32 current_symbol_index = 0;
    b8 started_reading_input = false;
    c8 parsed_input = INVALID_SYMBOL;

    do {
        raw_input_field = readInputRaw(input_data);
        parsed_input = parseInputRaw(&raw_input_field);

        if (!started_reading_input) {
            if (parsed_input == INTRA_CHARACTER_GAP || parsed_input == LETTER_GAP || parsed_input == WORD_GAP) {
                continue;
            }
            started_reading_input = true;
        }

        if (parsed_input == INTRA_CHARACTER_GAP) {
            continue;
        }
        else if (parsed_input != LETTER_GAP && parsed_input != WORD_GAP && parsed_input != INVALID_SYMBOL) {
            input_symbols_acquired[current_symbol_index] = parsed_input;
            current_symbol_index++;
        }

        if (current_symbol_index == MAX_MORSE_CODE_MESSAGE_LENGTH - 1) {
            break;
        }
    } while (parsed_input != LETTER_GAP && parsed_input != WORD_GAP && parsed_input != INVALID_SYMBOL);

    input_symbols_acquired[current_symbol_index] = '\0';

    return morseToASCII(input_symbols_acquired);
}

string readInput(InputData* const input_data, b8 enable_prefix, b8 enable_postfix) {

}