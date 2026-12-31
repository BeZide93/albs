#include "Sound/BiquadFilterBpf512.hpp"

#include "Raw.hpp"
#include "Sound/BiquadFilterBpf2048.hpp"
#include "Types.hpp"

extern nn::snd::BiquadFilterCoefs sBpf512Coefs[122];

nw::snd::internal::BiquadFilterBpf512::~BiquadFilterBpf512()
{

}

void nw::snd::internal::BiquadFilterBpf512::getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value)
{
    s32 index = toInt((2.0f - value) * value * 121.0f);
    if (index > 0x79) {
        index = 0x79;
    } else if (index < 0) {
        index = 0;
    }
    nn::snd::BiquadFilterCoefs* biquadFilterCoefs = &sBpf512Coefs[index];
    field<s32>(coefs, 0x0) = field<s32>(biquadFilterCoefs, 0x0);
    field<s32>(coefs, 0x4) = field<s32>(biquadFilterCoefs, 0x4);
    coefs->mA2 = (u16)biquadFilterCoefs->mA2;
}
