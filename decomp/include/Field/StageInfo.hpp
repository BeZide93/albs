#pragma once

#include "Sound/StageSoundKind.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// 0x20 bytes, as far as is known
class StageInfo
{
public:
    StageInfo(); // 001BAABC

    StageSoundKind mSoundKind; // 0
    sead::SafeString mName; // 4
    u8 unkC[0x8];
    sead::SafeString unk14; // 14
    u32 mFlags; // 1C
};
