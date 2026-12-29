#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

// A room in which the sign of a shadow Link can stand, with the name of the place.
// 0x10 bytes, as far as is known
class ShadowLinkRoom
{
public:
    s32 mRoom; // 0
    sead::SafeString mMessageLabel; // 4
    s32 mBattleStage; // C
};
