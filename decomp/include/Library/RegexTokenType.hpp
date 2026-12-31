#pragma once

#include "Types.hpp"

enum RegexTokenType : u8
{
    cRegexTokenType_Char = 0,
    cRegexTokenType_Or = 1,
    cRegexTokenType_BracketOpen = 2,
    cRegexTokenType_BracketOpenNot = 3,
    cRegexTokenType_BracketClose = 4,
    cRegexTokenType_Range = 5,
    cRegexTokenType_And = 6,
    cRegexTokenType_CharClass = 7,
    cRegexTokenType_NotCharClass = 8,
    cRegexTokenType_GroupOpen = 9,
    cRegexTokenType_GroupClose = 10,
    cRegexTokenType_ZeroOrOne = 11,
    cRegexTokenType_ZeroOrMore = 12,
    cRegexTokenType_OneOrMore = 13,
    cRegexTokenType_RepeatExactly = 14,
    cRegexTokenType_RepeatAtLeast = 15,
    cRegexTokenType_RepeatBetween = 16,
    cRegexTokenType_Anchor = 17,
    cRegexTokenType_End = 18,
};
