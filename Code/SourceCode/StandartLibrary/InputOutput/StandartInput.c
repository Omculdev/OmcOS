#include "StandartLibrary/InputOutput/StandartInput.h"
#include "Drivers/Key.h"
#include "Utils/Macros/InputOutput/InputOutputConstants.h"
#include <stdbool.h>
#include "Utils/Macros/InputOutput/MorseCode.h"
#include "Utils/Macros/General/UtilityMacros.h"
#include "StandartLibrary/InputOutput/MorseToASCII.h"
#include "StandartLibrary/General/Containers/DynamicArray.h"
#include "StandartLibrary/General/Memory/MemoryManager.h"
#include "Drivers/LED.h"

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
        while (keyHeld(input_data)) {
            pollKey(input_data);
        }
    }
    else {
        while (!keyHeld(input_data)) {
            pollKey(input_data);
        }
    }

    u32 interaction_time_milliseconds = TimerGetElapsedTimeMilliseconds(&input_data->input_timer);
    if (interaction_time_milliseconds > 0x7FFFFFFF) {
        interaction_time_milliseconds = 0x7FFFFFFF;
    }

    BitFieldAdd(&input_field, interaction_time_milliseconds);

    return input_field;
}

static c8 parseInputRaw(const BitField* const raw_input_bitfield) {
    u32 interaction_time_milliseconds = BitFieldGetValue(raw_input_bitfield, 0, 30);
    b8 key_was_being_pressed = BitFieldGetBitValue(raw_input_bitfield, 31);

    if (key_was_being_pressed) {
       if (interaction_time_milliseconds >= 0 && interaction_time_milliseconds <= (DOT_TIME_MILLISECONDS + DASH_TIME_MILLISECONDS)/2) {
            return DOT_SYMBOL;
       }
       else if (interaction_time_milliseconds > (DOT_TIME_MILLISECONDS + DASH_TIME_MILLISECONDS)/2 && interaction_time_milliseconds <= (DASH_TIME_MILLISECONDS*2)) {
            return DASH_SYMBOL;
       }
       else {
            return INVALID_SYMBOL;
       }
    }
    else {
        if (interaction_time_milliseconds >= 0 && interaction_time_milliseconds <= (INTRA_CHARACTER_PAUSE_TIME_MILLISECONDS + LETTER_PAUSE_TIME_MILLISECONDS)/2) {
            return INTRA_CHARACTER_GAP_SYMBOL;
        }
        else if (interaction_time_milliseconds > (INTRA_CHARACTER_PAUSE_TIME_MILLISECONDS + LETTER_PAUSE_TIME_MILLISECONDS)/2 && interaction_time_milliseconds <= (LETTER_PAUSE_TIME_MILLISECONDS*2)) {
            return LETTER_GAP_SYMBOL;
        }
        else {
            return WORD_GAP_SYMBOL;
        }
    }

    return INVALID_SYMBOL;
}

static c8 readCharacterInput(InputData* const input_data, c8* const gap_output) { // determines the input symbol and writes the gap that goes after it to gap_output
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
            switch (parsed_input) {
                case INTRA_CHARACTER_GAP_SYMBOL:
                case LETTER_GAP_SYMBOL:
                case WORD_GAP_SYMBOL:
                    continue;
                default:
                    started_reading_input = true;
                    break;
            }
        }

        switch (parsed_input) {
            case INTRA_CHARACTER_GAP_SYMBOL:
                continue;
            case LETTER_GAP_SYMBOL:
                (*gap_output) = LETTER_GAP_SYMBOL;
                break;
            case WORD_GAP_SYMBOL:
                (*gap_output) = WORD_GAP_SYMBOL;
                break;
            case INVALID_SYMBOL:
                return '\0';
            default:
                input_symbols_acquired[current_symbol_index] = parsed_input;
                current_symbol_index++;
                break;
        }

        if (current_symbol_index == MAX_MORSE_CODE_MESSAGE_LENGTH - 1) {
            break;
        }
    } while (parsed_input != LETTER_GAP_SYMBOL && parsed_input != WORD_GAP_SYMBOL && parsed_input != INVALID_SYMBOL);

    input_symbols_acquired[current_symbol_index] = '\0';

    return morseToASCII(input_symbols_acquired);
}

static b8 handleSpecialSymbol(MemoryManager* memory_manager, c8 special_symbol, DynamicArray* const output_array) {
    c8 symbol_to_add = special_symbol;

    if (!DynamicArrayClear(output_array)) {
        return false;
    }

    if (!DynamicArrayAppend(memory_manager, output_array, &symbol_to_add)) {
        return false;
    }

    symbol_to_add = '\0';
    if (!DynamicArrayAppend(memory_manager, output_array, &symbol_to_add)) {
        return false;
    }

    return true;
}

static b8 isSpecialSymbol(c8 symbol) {
    return symbol == MORSE_INPUT_START_SYMBOL ||
    symbol == MORSE_INPUT_END_OF_MESSAGE_SYMBOL ||
    symbol == MORSE_INPUT_END_OF_WORK_SYMBOL || 
    symbol == MORSE_INPUT_READY_TO_LISTEN_SYMBOL || 
    symbol == MORSE_INPUT_ERROR_SYMBOL;
}

static b8 readWordInput(MemoryManager* const memory_manager, InputData* const input_data, DynamicArray* const output_array, b8* is_special_symbol, c8* gap_output) {
    if (!DynamicArrayIsValid(output_array)) {
        return false;
    }

    if(!DynamicArrayClear(output_array)) {
        return false;
    }

    c8 input_symbol_acquired = INVALID_SYMBOL;
    c8 gap_acquired = INVALID_SYMBOL;
    (*is_special_symbol) = false;

    do {
        gap_acquired = INVALID_SYMBOL;

        input_symbol_acquired = readCharacterInput(input_data, &gap_acquired);
        if (gap_acquired == WORD_GAP_SYMBOL) {
            (*gap_output) = WORD_GAP_SYMBOL;
        }

        if (input_symbol_acquired != INVALID_SYMBOL && input_symbol_acquired != '\0') {
            if (isSpecialSymbol(input_symbol_acquired)) {
                if (!handleSpecialSymbol(memory_manager, input_symbol_acquired, output_array)) {
                    return false;
                }

                (*is_special_symbol) = true;
                return true;
            }

            if (!DynamicArrayAppend(memory_manager, output_array, &input_symbol_acquired)) {
                return false;
            }
        }
    } while (input_symbol_acquired != '\0' && gap_acquired != WORD_GAP_SYMBOL && input_symbol_acquired != INVALID_SYMBOL);

    input_symbol_acquired = '\0';
    if (!DynamicArrayAppend(memory_manager, output_array, &input_symbol_acquired)) {
        return false;
    }

    return true;
}

b8 readInput(MemoryManager* const memory_manager, InputData* const input_data, string const output_string, u32 max_output_size) {
    u32 maximum_output_size = 0;
    if (max_output_size == 0) {
        maximum_output_size = UINT32_MAX; 
    }
    else {
        maximum_output_size = max_output_size;
    }

    DynamicArray complete_input_acquired;
    DynamicArrayInit(memory_manager, &complete_input_acquired,1);

    DynamicArray input_word_acquired;
    DynamicArrayInit(memory_manager, &input_word_acquired, 1);

    b8 is_special_symbol = false;
    b8 message_finished = false;
    c8 gap_acquired = INVALID_SYMBOL;
    c8 input_word_first_byte = INVALID_SYMBOL;

    u32 bytes_currently_saved = 0;
    do {
        is_special_symbol = false;

        if (!DynamicArrayClear(&input_word_acquired)) {
            DynamicArrayDestroy(memory_manager, &input_word_acquired);
            DynamicArrayDestroy(memory_manager, &complete_input_acquired);
            return false;
        }
    
        if (!readWordInput(memory_manager, input_data, &input_word_acquired, &is_special_symbol, &gap_acquired)) {
            DynamicArrayDestroy(memory_manager, &input_word_acquired);
            DynamicArrayDestroy(memory_manager, &complete_input_acquired);
            return false;
        }

        DynamicArrayGet(&input_word_acquired, 0, &input_word_first_byte);
        if (is_special_symbol && input_word_first_byte != MORSE_INPUT_END_OF_MESSAGE_SYMBOL) {
            continue;
        }
        else if (is_special_symbol && input_word_first_byte == MORSE_INPUT_END_OF_MESSAGE_SYMBOL) {
            message_finished = true;
        }
    
        if (!message_finished) {
            if (!DynamicArrayCopy(memory_manager, &input_word_acquired, &complete_input_acquired, 0, bytes_currently_saved, input_word_acquired.size -1)) { // last byte is \0, skipped 
                DynamicArrayDestroy(memory_manager, &input_word_acquired);
                DynamicArrayDestroy(memory_manager, &complete_input_acquired);
                return false;
            }
            bytes_currently_saved += input_word_acquired.size - 1;

            if (gap_acquired != INVALID_SYMBOL) {
                if (!DynamicArrayAppend(memory_manager, &complete_input_acquired, " ")) {
                    DynamicArrayDestroy(memory_manager, &input_word_acquired);
                    DynamicArrayDestroy(memory_manager, &complete_input_acquired);
                    return false;
                }
                gap_acquired = INVALID_SYMBOL;
                bytes_currently_saved++;
            }
        }

    } while (input_word_first_byte != MORSE_INPUT_END_OF_MESSAGE_SYMBOL);

    if (!DynamicArrayToString(&complete_input_acquired, output_string, maximum_output_size, 0, complete_input_acquired.size)) {
        DynamicArrayDestroy(memory_manager, &input_word_acquired);
        DynamicArrayDestroy(memory_manager, &complete_input_acquired);
        return false;
    }

    DynamicArrayDestroy(memory_manager, &input_word_acquired);
    DynamicArrayDestroy(memory_manager, &complete_input_acquired);

    return true;
}