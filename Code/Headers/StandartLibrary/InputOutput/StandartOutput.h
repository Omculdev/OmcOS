#include "StandartLibrary/General/Timer.h"
#include "Utils/General/Types.h"

#ifndef STANDARTOUTPUT

typedef struct {
    Timer output_timer;
} OutputData;

void initOutputData(OutputData* const output_data);

void LEDPrintDot(OutputData* const output_data);
void LEDPrintDash(OutputData* const output_data);

void LEDPrintPauseInSymbol(OutputData* const output_data);
void LEDPrintPauseLetter(OutputData* const output_data);
void LEDPrintPauseWord(OutputData* const output_data);

void LEDPrintChar(OutputData* const output_data, c8 character);
void LEDPrint(OutputData* const output_data, const string str);

#define STANDARTOUTPUT
#endif