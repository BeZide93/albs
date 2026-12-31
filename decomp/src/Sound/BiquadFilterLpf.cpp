#include "Sound/BiquadFilterLpf.hpp"

#include "Raw.hpp"
#include "Sound/BiquadFilterBpf2048.hpp"
#include "Types.hpp"

extern nn::snd::BiquadFilterCoefs sLpfCoefs[112];

nw::snd::internal::BiquadFilterLpf::~BiquadFilterLpf()
{

}

void nw::snd::internal::BiquadFilterLpf::getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value)
{
    s32 index = toInt(value * 111.0f);
    if (index > 0x6F) {
        index = 0x6F;
    } else if (index < 0) {
        index = 0;
    }
    nn::snd::BiquadFilterCoefs* biquadFilterCoefs = &sLpfCoefs[index];
    field<s32>(coefs, 0x0) = field<s32>(biquadFilterCoefs, 0x0);
    field<s32>(coefs, 0x4) = field<s32>(biquadFilterCoefs, 0x4);
    coefs->mA2 = (u16)biquadFilterCoefs->mA2;
}
