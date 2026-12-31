#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class Viewport; } }

// 0x10 bytes, as far as is known
class nn::gr::Viewport
{
public:
    u32* makeCommand(u32* command); // 00563A5C

    s32 mX; // 0
    s32 mY; // 4
    s32 mWidth; // 8
    s32 mHeight; // C
};
