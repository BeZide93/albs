#include "Sound/BiquadFilterHpf.hpp"

#include "Raw.hpp"
#include "Sound/BiquadFilterBpf2048.hpp"
#include "Types.hpp"

extern nn::snd::BiquadFilterCoefs sHpfCoefs[97];

nw::snd::internal::BiquadFilterHpf::~BiquadFilterHpf()
{

}

void nw::snd::internal::BiquadFilterHpf::getCoefs(s32 type, nn::snd::BiquadFilterCoefs* coefs, f32 value)
{
    s32 index = toInt(value * 96.0f);
    if (index > 0x60) {
        index = 0x60;
    } else if (index < 0) {
        index = 0;
    }
    nn::snd::BiquadFilterCoefs* biquadFilterCoefs = &sHpfCoefs[index];
    field<s32>(coefs, 0x0) = field<s32>(biquadFilterCoefs, 0x0);
    field<s32>(coefs, 0x4) = field<s32>(biquadFilterCoefs, 0x4);
    coefs->mA2 = (u16)biquadFilterCoefs->mA2;
}
