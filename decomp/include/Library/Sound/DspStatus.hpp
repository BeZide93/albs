#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class DspStatus; } }

// 0x20 bytes, as far as is known
class nn::snd::DspStatus
{
public:
    u8 unk0[0x2];
    u16 mDroppedFrameNum; // 2
    u8 unk4[0x1c];
};
