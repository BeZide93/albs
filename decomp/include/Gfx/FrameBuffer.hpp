#pragma once

#include "Gfx/RenderStateCommands.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0016E5A0_0;
struct S_00580AE8;
struct S_00580C50;
namespace sead { class FrameBuffer; }

// 0x8 bytes, as far as is known
struct S_00580AE8
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00580C50
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_0016E5A0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x64 bytes, as far as is known
class sead::FrameBuffer
{
public:
    void bind(); // 0057D740

    S_0016E5A0_0* unk0; // 0
    sead::Vector2f mVirtualSize; // 4
    sead::Vector2f mPhysicalMin; // C
    sead::Vector2f mPhysicalMax; // 14
    sead::RenderBuffer unk1C; // 1C
};
