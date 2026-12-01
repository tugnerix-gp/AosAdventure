//#define DEBUG

#include <DebugPrint.h>
#include <MShell.h>
#include "Rant_Test8bit.h"
#include "Rant.h"

RantTest8Bit::RantTest8Bit()
    :    Task(TASK_INTERVAL_RANT_TEST8BIT)
{
}

RantTest8Bit::~RantTest8Bit()
{
}

void RantTest8Bit::run()
{
    uint32_t bits;
    if (rant.get(&bits)){
        for (int i = 0; i < 32/8; ++i){
            ++count[bits & 0xFF];
            bits >>= 8;
        }
    }
}

void RantTest8Bit::print()
{
    for (int i = 0; i < SIZE_8BIT; ++i){
        shell.PRINT_VAR(i);
        shell.PRINT(" : ");
        shell.PRINT_VAR_LN(count[i]);
    }
}

