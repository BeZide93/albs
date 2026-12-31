#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class AlphaTest; } }
namespace nn { namespace gr { class RenderState; } }

// 0x8 bytes, as far as is known
class nn::gr::AlphaTest
{
public:
    bool mIsEnabled; // 0
    u8 mReference; // 1
    u8 mFunction; // 2
    u8 unk3[0x1];
    nn::gr::RenderState* mParent; // 4
};
