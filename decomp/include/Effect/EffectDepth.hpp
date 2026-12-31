#pragma once

#include "Types.hpp"

class EffectDrawEntry;
struct S_002E3990_10;
struct S_002E3990_8;
struct S_002E3990_C;
struct S_003CC030;
namespace nw { namespace eft { class EmitterSet; } }

// 0x8 bytes, as far as is known
class EffectDrawEntry
{
public:
    nw::eft::EmitterSet* mEmitterSet; // 0
    f32 mDepth; // 4
};

// 0x8 bytes, as far as is known
struct S_002E3990_C
{
    S_003CC030* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002E3990_8
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_002E3990_10
{
    s32 unk0; // 0
    s32 unk4; // 4
};

s32 compareEffectDepth(EffectDrawEntry* a, EffectDrawEntry* b); // 002E3990
