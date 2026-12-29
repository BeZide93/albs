#pragma once

#include "Types.hpp"

struct S_00562060_;
namespace nn { namespace gr { class FrameBufferAccess; } }
namespace nn { namespace gr { class WBuffer; } }

// 0x18 bytes, as far as is known
class nn::gr::WBuffer
{
public:
    f32 mScale; // 0
    bool mIsPolygonOffsetEnabled; // 4
    u8 unk5[0x3];
    f32 mPolygonOffset; // 8
    f32 mNear; // C
    f32 mFar; // 10
    u8 mDepthBits; // 14
    u8 unk15[0x3];
};

// 0x10 bytes, as far as is known
struct S_00562060_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

u32* writeWBuffer(nn::gr::WBuffer* state, u32* commands); // 00562060
u32* writeBufferAccess(nn::gr::FrameBufferAccess* state, u32* commands, bool isFlushing); // 00562280
