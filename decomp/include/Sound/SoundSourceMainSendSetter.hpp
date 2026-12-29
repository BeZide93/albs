#pragma once

#include "Types.hpp"

struct S_002974F0_0_8;
class SoundSource;
class SoundSourceMainSendSetter;
class SoundSourceMgr;

// Passes the value of a Fader on to all sound sources.
// 0x4 bytes, as far as is known
class SoundSourceMainSendSetter
{
public:
    void set(f32 value); // 002974F0

    SoundSourceMgr* mMgr; // 0
};

// 0x4 bytes, as far as is known
struct S_002974F0_0_8
{
    SoundSource* unk0; // 0
};
