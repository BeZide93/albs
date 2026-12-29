#pragma once

#include "Types.hpp"

struct S_003DB6DC_8;
namespace nn { namespace snd { class Voice; } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }

// 0x4 bytes, as far as is known
struct S_003DB6DC_8
{
    u8 unk0[0x4];
};

namespace nn { namespace snd { nn::snd::Voice* allocVoice(s32 priority, s32 callback, nw::snd::internal::driver::MultiVoice* callbackArg); } } // 003DB6DC
