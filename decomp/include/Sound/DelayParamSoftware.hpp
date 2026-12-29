#pragma once

#include "Sound/AudioFxParam.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class DelayParamSoftware; }

// The settings that a sead::AudioFxSoftwareDelay takes.
// 0x4 bytes, as far as is known
class sead::DelayParamSoftware : public sead::AudioFxParam
{
public:
    SEAD_RTTI_OVERRIDE(sead::DelayParamSoftware, sead::AudioFxParam);
};
