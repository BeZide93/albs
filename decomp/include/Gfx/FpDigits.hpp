#pragma once

#include "Types.hpp"

// What _fp_digits found: the exponent of the first digit, how many there are, and whether they end where they were asked to.
// 0xc bytes, as far as is known
class FpDigits
{
public:
    s32 mExponent; // 0
    s32 mCount; // 4
    s32 mIsFixed; // 8
};
