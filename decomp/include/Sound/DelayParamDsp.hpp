#pragma once

#include "Sound/AudioFxNwDelay.hpp"
#include "Sound/AudioFxParam.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class DelayParamDsp; }

// 0x14 bytes
class sead::DelayParamDsp : public sead::AudioFxParam
{
public:
    SEAD_RTTI_OVERRIDE(sead::DelayParamDsp, sead::AudioFxParam);
    DelayParamDsp(); // 0010B8F0

    nn::snd::DelayParam mParam; // 4
};
