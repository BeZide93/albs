#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

// 0xc bytes, as far as is known
class EffectLightInfo
{
public:
    ~EffectLightInfo(); // 00437410

    s8 mPriority; // 0
    bool mIsLoop; // 1
    u8 unk2[0x2];
    sead::SafeString mName; // 4
};
