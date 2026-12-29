#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// 0x28 bytes, as far as is known
class StageEntrance
{
public:
    StageEntrance(); // 00234BEC

    sead::Vector3f mPosition; // 0
    sead::Vector3f mStartPosition; // C
    s32 mAngle; // 18
    s16 mIsRestart; // 1C
    s16 mRoom; // 1E
    s16 mPlacementId; // 20
    s16 mLinkId; // 22
    sead::SafeString* mName; // 24
};
