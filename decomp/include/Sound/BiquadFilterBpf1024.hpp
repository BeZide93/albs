#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class BiquadFilterCoefs; } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf1024; } } }

// Filter type 4: lets the sounds around 1024 Hz through.
// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterBpf1024
{
public:
    virtual ~BiquadFilterBpf1024(); // 0041273C v00
    virtual void getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value); // 0056C524 v08

};
