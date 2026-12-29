#pragma once

#include "Types.hpp"

enum RegexParseResult
{
    cRegexParseResult_Ok = 0,
    cRegexParseResult_SequenceEnd = 1,
    cRegexParseResult_NoMemory = 2,
    cRegexParseResult_UnmatchedGroup = 3,
    cRegexParseResult_NothingToRepeat = 4,
    cRegexParseResult_UnmatchedBracket = 5,
    cRegexParseResult_EmptyBrackets = 6,
    cRegexParseResult_BadRange = 7,
    cRegexParseResult_UnexpectedToken = 8,
};
