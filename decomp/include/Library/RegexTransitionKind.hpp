#pragma once

#include "Types.hpp"

enum RegexTransitionKind : u8
{
    cRegexTransitionKind_Epsilon = 1,
    cRegexTransitionKind_Char = 2,
    cRegexTransitionKind_CharSet = 3,
    cRegexTransitionKind_Anchor = 4,
};
