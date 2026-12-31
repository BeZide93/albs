#pragma once

#include "Types.hpp"

enum RegexLexerError
{
    cRegexLexerError_None = 0,
    cRegexLexerError_NoMemory = 1,
    cRegexLexerError_UnmatchedQuoteEnd = 2,
    cRegexLexerError_BadRepeat = 3,
    cRegexLexerError_TrailingBackslash = 4,
    cRegexLexerError_UnknownEscape = 5,
    cRegexLexerError_BadHex = 6,
    cRegexLexerError_BadOctal = 7,
    cRegexLexerError_BadControlChar = 8,
    cRegexLexerError_BadClassName = 9,
};
