#pragma once

#include "Types.hpp"

class ByamlIter;

// What the table of the actors says about one of them as a whole: whether it is clipped, how it is lit and turned, and how much memory a mass of it needs.
// 0x18 bytes, as far as is known
class ActorGeneralParam
{
public:
    void load(ByamlIter* iter); // 00393508

    bool mIsValid; // 0
    u8 mIsClip; // 1
    u8 mLightType; // 2
    u8 mGroundColor; // 3
    s32 mExtraName; // 4
    s32 mMassByteSize; // 8
    f32 mRotationScale; // C
    f32 mRotateNorthScale; // 10
    f32 mExecutableDistance; // 14
};
