#include "StandartLibrary/InputOutput/StandartOutput.h"
#include "Drivers/LED.h"
#include "Utils/Macros/InputOutput/InputOutputConstants.h"
#include "Utils/Macros/InputOutput/MorseCode.h"
#include <stdbool.h>

static const string ASCII_symbols_to_morse[128] = {
    ['A'] = MORSE_A,
    ['B'] = MORSE_B,
    ['C'] = MORSE_C,
    ['D'] = MORSE_D,
    ['E'] = MORSE_E,
    ['F'] = MORSE_F,
    ['G'] = MORSE_G,
    ['H'] = MORSE_H,
    ['I'] = MORSE_I,
    ['J'] = MORSE_J,
    ['K'] = MORSE_K,
    ['L'] = MORSE_L,
    ['M'] = MORSE_M,
    ['N'] = MORSE_N,
    ['O'] = MORSE_O,
    ['P'] = MORSE_P,
    ['Q'] = MORSE_Q,
    ['R'] = MORSE_R,
    ['S'] = MORSE_S,
    ['T'] = MORSE_T,
    ['U'] = MORSE_U,
    ['V'] = MORSE_V,
    ['W'] = MORSE_W,
    ['X'] = MORSE_X,
    ['Y'] = MORSE_Y,
    ['Z'] = MORSE_Z,
};

void OutputDataInit(OutputData* const output_data) {
    TimerInit(&output_data->output_timer,true);
}

static void basicLEDPrint(OutputData* const output_data, b8 enable, u32 time) {
    if (enable) {
        enableLED();
    }
    else {
        disableLED();
    }

    TimerReset(&output_data->output_timer, true);
    while (TimerGetElapsedTimeMilliseconds(&output_data->output_timer) <= time) {}
    if (enable) {
        disableLED();
    }
} 

void LEDPrintDot(OutputData* const output_data) {
    basicLEDPrint(output_data, true, DOT_TIME_MILLISECONDS);
}

void LEDPrintDash(OutputData* const output_data) {
    basicLEDPrint(output_data, true, DASH_TIME_MILLISECONDS);
}

void LEDPrintPauseInSymbol(OutputData* const output_data) {
    basicLEDPrint(output_data, false, IN_SYMBOL_PAUSE_TIME_MILLISECONDS);
}

void LEDPrintPauseLetter(OutputData* const output_data) {
    basicLEDPrint(output_data, false, LETTER_PAUSE_TIME_MILLISECONDS);
}

void LEDPrintPauseWord(OutputData* const output_data) {
    basicLEDPrint(output_data, false, WORD_PAUSE_TIME_MILLISECONDS);
}

void LEDPrintChar(OutputData* const output_data, c8 character) {
    const string morse_character = ASCII_symbols_to_morse[(u32)(character)];
    if (morse_character == NULL) {
        return;
    }

    u32 character_morse_index = 0;
    while (morse_character[character_morse_index] != '\0') {

        if (morse_character[character_morse_index] == '.') {
            LEDPrintDot(output_data);
        }
        else if (morse_character[character_morse_index] == '-') {
            LEDPrintDash(output_data);
        }
        else {
            return;
        }
        
        if (morse_character[character_morse_index+1] != '\0') {
            LEDPrintPauseInSymbol(output_data); // so symbol and letter pause dont overlap
        }
        character_morse_index++;
    }
    LEDPrintPauseLetter(output_data);
}

void LEDPrint(OutputData* const output_data, const string str) {
    u32 string_character_index = 0;

    while (str[string_character_index] != '\0') {
        if (str[string_character_index] == ' ') {
            LEDPrintPauseWord(output_data);
        }
        else if (ASCII_symbols_to_morse[(u32)(str[string_character_index])] != NULL) {
            LEDPrintChar(output_data, str[string_character_index]);
        }
        else {
            return;
        }
        string_character_index++;
    }
}
