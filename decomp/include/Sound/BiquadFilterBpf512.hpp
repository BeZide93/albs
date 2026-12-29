#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class BiquadFilterCoefs; } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf512; } } }

// Filter type 3: lets the sounds around 512 Hz through.
// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterBpf512
{
public:
    virtual ~BiquadFilterBpf512(); // 00410AF8 v00
    virtual void getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value); // 0056BB80 v08

};
