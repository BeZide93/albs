#include "Sound/BiquadFilterBpf1024.hpp"

#include "Raw.hpp"
#include "Sound/BiquadFilterBpf2048.hpp"
#include "Types.hpp"

extern nn::snd::BiquadFilterCoefs sBpf1024Coefs[93];

nw::snd::internal::BiquadFilterBpf1024::~BiquadFilterBpf1024()
{

}

void nw::snd::internal::BiquadFilterBpf1024::getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value)
{
    s32 index = toInt((2.0f - value) * value * 92.0f);
    if (index > 0x5C) {
        index = 0x5C;
    } else if (index < 0) {
        index = 0;
    }
    nn::snd::BiquadFilterCoefs* biquadFilterCoefs = &sBpf1024Coefs[index];
    field<s32>(coefs, 0x0) = field<s32>(biquadFilterCoefs, 0x0);
    field<s32>(coefs, 0x4) = field<s32>(biquadFilterCoefs, 0x4);
    coefs->mA2 = (u16)biquadFilterCoefs->mA2;
}
