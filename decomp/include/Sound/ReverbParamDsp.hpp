#pragma once

#include "Sound/AudioFxParam.hpp"
#include "Sound/AudioFxSoftwareReverb.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ReverbParamDsp; }

// 0x28 bytes
class sead::ReverbParamDsp : public sead::AudioFxParam
{
public:
    SEAD_RTTI_OVERRIDE(sead::ReverbParamDsp, sead::AudioFxParam);
    ReverbParamDsp(); // 0010B930

    nn::snd::ReverbParam mParam; // 4
};
