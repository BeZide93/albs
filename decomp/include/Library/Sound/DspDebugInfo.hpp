#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class DspDebugInfo; } }

// 0x260 bytes, as far as is known
class nn::snd::DspDebugInfo
{
public:
    s32 mFrameCycles; // 0
    u8 unk4[0x4];
    s32 mDspCycles; // 8
    u8 unkC[0x254];
};
