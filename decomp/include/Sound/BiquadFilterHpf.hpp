#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class BiquadFilterCoefs; } }
namespace nw { namespace snd { namespace internal { class BiquadFilterHpf; } } }

// Filter type 2: lets the high sounds through.
// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterHpf
{
public:
    virtual ~BiquadFilterHpf(); // 00410838 v00
    virtual void getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value); // 0056A988 v08

};
