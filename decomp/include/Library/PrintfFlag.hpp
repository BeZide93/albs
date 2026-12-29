#pragma once

#include "Types.hpp"

enum PrintfFlag
{
    cPrintfFlag_Left = 1,
    cPrintfFlag_Plus = 2,
    cPrintfFlag_Space = 4,
    cPrintfFlag_Alternate = 8,
    cPrintfFlag_Zero = 16,
    cPrintfFlag_Precision = 32,
    cPrintfFlag_Long = 64,
    cPrintfFlag_LongLong = 128,
    cPrintfFlag_Short = 256,
    cPrintfFlag_Char = 1024,
    cPrintfFlag_UpperCase = 2048,
};
