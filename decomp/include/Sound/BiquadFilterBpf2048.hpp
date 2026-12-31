#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class BiquadFilterCoefs; } }
namespace nw { namespace snd { namespace internal { class BiquadFilterBpf2048; } } }

// 0xa bytes, as far as is known
class nn::snd::BiquadFilterCoefs
{
public:
    void clear(); // 0058FAEC

    s16 mB0; // 0
    s16 mB1; // 2
    s16 mB2; // 4
    s16 mA1; // 6
    s16 mA2; // 8
};

// Filter type 5: lets the sounds around 2048 Hz through.
// 0x4 bytes, as far as is known
class nw::snd::internal::BiquadFilterBpf2048
{
public:
    virtual ~BiquadFilterBpf2048(); // 00412740 v00
    virtual void getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value); // 0056C588 v08

};
