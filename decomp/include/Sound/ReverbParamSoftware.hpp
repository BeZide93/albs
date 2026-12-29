#pragma once

#include "Sound/AudioFxParam.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ReverbParamSoftware; }

// The settings that a sead::AudioFxSoftwareReverb takes.
// 0x4 bytes, as far as is known
class sead::ReverbParamSoftware : public sead::AudioFxParam
{
public:
    SEAD_RTTI_OVERRIDE(sead::ReverbParamSoftware, sead::AudioFxParam);
};
