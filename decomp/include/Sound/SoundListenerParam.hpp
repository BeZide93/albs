#pragma once

#include "Types.hpp"

// 0x18 bytes, as far as is known
class SoundListenerParam
{
public:
    f32 mInteriorSize; // 0
    f32 mMaxVolumeDistance; // 4
    f32 mUnitDistance; // 8
    u32 mUserParam; // C
    f32 unk10; // 10
    f32 unk14; // 14
};
