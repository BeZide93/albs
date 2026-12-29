#pragma once

#include "Types.hpp"

namespace nn { namespace gr { class Scissor; } }

// 0x1c bytes, as far as is known
class nn::gr::Scissor
{
public:
    u32* makeCommand(u32* command); // 00563170

    bool mIsEnabled; // 0
    u8 unk1[0x3];
    s32 mX; // 4
    s32 mY; // 8
    s32 mWidth; // C
    s32 mHeight; // 10
    s32 mBufferWidth; // 14
    s32 mBufferHeight; // 18
};
