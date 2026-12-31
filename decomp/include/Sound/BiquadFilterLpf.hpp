#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class BiquadFilterCoefs; } }
namespace nw { namespace snd { namespace internal { class BiquadFilterLpf; } } }

// Filter type 1: lets the low sounds through.
// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterLpf
{
public:
    virtual ~BiquadFilterLpf(); // 0041083C v00
    virtual void getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value); // 0056A9DC v08

};
