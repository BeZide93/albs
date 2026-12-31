#pragma once

#include "Types.hpp"

namespace nw { namespace font { class CommandCallState; } }

// 0x14 bytes, as far as is known
class nw::font::CommandCallState
{
public:
    u32* mCommand; // 0
    u32* mBuffer; // 4
    u32* mCurrentPart; // 8
    u32* mPartSizeWord; // C
    s32 mFirstPartSize; // 10
};
