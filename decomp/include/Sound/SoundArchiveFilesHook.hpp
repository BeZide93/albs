#pragma once

#include "Types.hpp"

struct S_C_006F0424_114_0;
struct S_C_006F0424_20_0;
struct S_C_006F0424_6C_0;
struct S_C_006F0424_B8_0;
namespace nw { namespace snd { class SoundArchiveFilesHook; } }

// 0x14 bytes, as far as is known
struct S_C_006F0424_114_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x8 bytes, as far as is known
class nw::snd::SoundArchiveFilesHook
{
public:
    S_C_006F0424_114_0* unk0; // 0
    bool mIsEnabled; // 4
    u8 unk5[0x3];
};

// 0x8 bytes, as far as is known
struct S_C_006F0424_20_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006F0424_6C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006F0424_B8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};
