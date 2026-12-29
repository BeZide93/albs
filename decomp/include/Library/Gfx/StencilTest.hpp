#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class RenderState; } }
namespace nn { namespace gr { class StencilTest; } }

// 0x18 bytes, as far as is known
class nn::gr::StencilTest
{
public:
    bool mIsEnabled; // 0
    u8 mWriteMask; // 1
    u8 unk2[0x2];
    u8 mFunction; // 4
    u8 unk5[0x3];
    s32 mReference; // 8
    s32 mCompareMask; // C
    u8 mFailOperation; // 10
    u8 mDepthFailOperation; // 11
    u8 mPassOperation; // 12
    u8 unk13[0x1];
    nn::gr::RenderState* mParent; // 14
};
