#include "StandartLibrary/InputOutput/MorseToASCII.h"
#include "Utils/Macros/InputOutput/InputOutputConstants.h"
#include "Utils/Macros/General/UtilityMacros.h"
#include "Utils/Macros/InputOutput/MorseCode.h"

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

    ['0'] = MORSE_0,
    ['1'] = MORSE_1,
    ['2'] = MORSE_2,
    ['3'] = MORSE_3,
    ['4'] = MORSE_4,
    ['5'] = MORSE_5,
    ['6'] = MORSE_6,
    ['7'] = MORSE_7,
    ['8'] = MORSE_8,
    ['9'] = MORSE_9,

    ['.'] = MORSE_PERIOD,
    [','] = MORSE_COMMA,
    ['?'] = MORSE_QUESTION_MARK,
    ['\''] = MORSE_APOSTROPHE,
    ['!'] = MORSE_EXCLAMATION_MARK,
    ['/'] = MORSE_SLASH,
    ['('] = MORSE_BRACKET_OPEN,
    [')'] = MORSE_BRACKET_CLOSE,
    ['&'] = MORSE_AMPERSAND,
    [':'] = MORSE_COLON,
    [';'] = MORSE_SEMICOLON,
    ['='] = MORSE_EQUALS,
    ['+'] = MORSE_PLUS,
    ['-'] = MORSE_MINUS,
    ['_'] = MORSE_UNDERSCORE,
    ['\"'] = MORSE_QUOTE,
    ['@'] = MORSE_AT,
    ['$'] = MORSE_DOLLAR_SIGN,

    [MORSE_INPUT_START_SYMBOL] = MORSE_INPUT_START,
    [MORSE_INPUT_END_OF_MESSAGE_SYMBOL] = MORSE_INPUT_END_OF_MESSAGE,
    [MORSE_INPUT_END_OF_WORK_SYMBOL] = MORSE_INPUT_END_OF_WORK,
    [MORSE_INPUT_READY_TO_LISTEN_SYMBOL] = MORSE_INPUT_READY_TO_LISTEN,
    [MORSE_INPUT_ERROR_SYMBOL] = MORSE_INPUT_ERROR
};

c8 morseToASCII(string morse_string) {
    c8 symbol_acquired = INVALID_SYMBOL;
    for (u32 ascii_table_index = 0; ascii_table_index < ASCII_SYMBOL_AMOUNT; ascii_table_index++) {
        if (ASCII_symbols_to_morse[ascii_table_index] == morse_string) {
            symbol_acquired = (c8)(ascii_table_index);
        }
    }
    
    return symbol_acquired;
}

string ASCIIToMorse(c8 ascii_character) {
    return ASCII_symbols_to_morse[(u32)(ascii_character)];
}