#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class FaderCallback;
struct S_C_006F43D0_0;

// 0x6c bytes, as far as is known
struct S_C_006F43D0_0
{
    s32 unk0; // 0
    u8 unk4[0x44];
    s32 unk48; // 48
    u8 unk4C[0x14];
    sead::BufferedSafeString unk60; // 60
};

// Whoever wants the value of a Fader whenever it changes.
// 0x4 bytes, as far as is known
class FaderCallback
{
public:
    s32* unk0; // 0
};
