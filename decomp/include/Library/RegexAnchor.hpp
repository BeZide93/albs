#pragma once

#include "Types.hpp"

enum RegexAnchor : u8
{
    cRegexAnchor_LineStart = 0,
    cRegexAnchor_LineEnd = 1,
    cRegexAnchor_WordBoundary = 2,
    cRegexAnchor_NotWordBoundary = 3,
    cRegexAnchor_TextStart = 4,
    cRegexAnchor_TextEnd = 5,
    cRegexAnchor_TextEndOrLastLine = 6,
};
