#include "Sound/BiquadFilterBpf2048.hpp"

#include "Raw.hpp"
#include "Types.hpp"

extern nn::snd::BiquadFilterCoefs sBpf2048Coefs[93];

nw::snd::internal::BiquadFilterBpf2048::~BiquadFilterBpf2048()
{

}

void nw::snd::internal::BiquadFilterBpf2048::getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value)
{
    s32 index = toInt((2.0f - value) * value * 92.0f);
    if (index > 0x5C) {
        index = 0x5C;
    } else if (index < 0) {
        index = 0;
    }
    nn::snd::BiquadFilterCoefs* biquadFilterCoefs = &sBpf2048Coefs[index];
    field<s32>(coefs, 0x0) = field<s32>(biquadFilterCoefs, 0x0);
    field<s32>(coefs, 0x4) = field<s32>(biquadFilterCoefs, 0x4);
    coefs->mA2 = (u16)biquadFilterCoefs->mA2;
}
