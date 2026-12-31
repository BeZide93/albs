#pragma once

#include "Sound/AudioFxParam.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class DelayParamNw; }

// The settings that a sead::AudioFxNwDelay takes.
// 0x4 bytes, as far as is known
class sead::DelayParamNw : public sead::AudioFxParam
{
public:
    SEAD_RTTI_OVERRIDE(sead::DelayParamNw, sead::AudioFxParam);
};
