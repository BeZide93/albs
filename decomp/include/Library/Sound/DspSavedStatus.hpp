#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class DspSavedStatus; } }

// 0x1080 bytes, as far as is known
class nn::snd::DspSavedStatus
{
public:
    u8 unk0[0x1080];
};
