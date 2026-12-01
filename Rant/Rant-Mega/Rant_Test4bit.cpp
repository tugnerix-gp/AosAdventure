//#define DEBUG

#include <DebugPrint.h>
#include <MShell.h>
#include "Rant_Test4bit.h"
#include "Rant.h"

RantTest4Bit::RantTest4Bit()
    :    Task(TASK_INTERVAL_RANT_TEST4BIT)
{
}

RantTest4Bit::~RantTest4Bit()
{
}

void RantTest4Bit::run()
{
    uint32_t bits;
    if (rant.get(&bits)){
        for (int i = 0; i < 32/4; ++i){
            ++count[bits & 0xF];
            bits >>= 4;
        }
    }
}

void RantTest4Bit::print()
{
    for (int i = 0; i < SIZE_4BIT; ++i){
        shell.PRINT_VAR(i);
        shell.PRINT(" : ");
        shell.PRINT_VAR_LN(count[i]);
    }
}

