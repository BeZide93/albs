#pragma once

#include "Types.hpp"

struct S_00409348;
struct S_00409348_;
namespace sead { class AudioPlayerSetupArg; }
namespace sead { class Heap; }

// 0x21c bytes, as far as is known
struct S_00409348_
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x204];
    S_00409348* unk218; // 218
};

// 0x8 bytes, as far as is known
struct S_00409348
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
class sead::AudioPlayerSetupArg
{
public:
    f32 mStreamBufferScale; // 0
    s32 mStreamCacheSizePerSound; // 4
    s32 mUserParamSizePerSound; // 8
    sead::Heap* mHeap; // C
};
