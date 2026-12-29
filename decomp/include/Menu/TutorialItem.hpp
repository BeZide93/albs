#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

// 0xc bytes, as far as is known
class TutorialItem
{
public:
    sead::SafeString mLabel; // 0
    f32 mIconFrame; // 8
};
