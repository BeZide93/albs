#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class DepthTest; } }
namespace nn { namespace gr { class RenderState; } }
namespace nn { namespace gr { class ShadowMap; } }

// 0x8 bytes, as far as is known
class nn::gr::DepthTest
{
public:
    bool mIsEnabled; // 0
    bool mIsWriting; // 1
    u8 mFunction; // 2
    u8 unk3[0x1];
    nn::gr::RenderState* mParent; // 4
};

// 0x18 bytes, as far as is known
class nn::gr::ShadowMap
{
public:
    bool mIsEnabled; // 0
    bool mIsPerspective; // 1
    u8 unk2[0x2];
    f32 mBias; // 4
    u8 unk8[0x4];
    f32 mPenumbraBias; // C
    f32 mPenumbraScale; // 10
    nn::gr::RenderState* mParent; // 14
};

u32* writeDepthTest(nn::gr::DepthTest* state, u32* commands, bool isWritingAccess); // 00562488
u32* writeShadowMap(nn::gr::ShadowMap* state, u32* commands, bool isWritingAccess, bool isDummyUsed); // 00562530
