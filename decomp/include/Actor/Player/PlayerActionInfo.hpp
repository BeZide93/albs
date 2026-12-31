#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

// The message on the A button for an action, and when it is allowed: bits 0 and 1 speak of being merged into a wall, 2 and 3 of being in the air, 4 and 5 of carrying something (the first of each pair: only then; the second: then, too).
// 0xc bytes, as far as is known
class PlayerActionInfo
{
public:
    sead::SafeString mLabel; // 0
    u32 mFlags; // 8
};
