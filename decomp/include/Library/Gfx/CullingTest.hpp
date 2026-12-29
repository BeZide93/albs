#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class CullingTest; } }
namespace nn { namespace gr { class RenderState; } }

// 0x8 bytes, as far as is known
class nn::gr::CullingTest
{
public:
    bool mIsEnabled; // 0
    u8 mFrontFace; // 1
    u8 mCulledFace; // 2
    u8 unk3[0x1];
    nn::gr::RenderState* mParent; // 4
};
