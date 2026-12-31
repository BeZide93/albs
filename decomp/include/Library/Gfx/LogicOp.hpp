#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class LogicOp; } }
namespace nn { namespace gr { class RenderState; } }

// 0x8 bytes, as far as is known
class nn::gr::LogicOp
{
public:
    bool mIsEnabled; // 0
    u8 mOperation; // 1
    u8 unk2[0x2];
    nn::gr::RenderState* mParent; // 4
};
