#pragma once

#include "Sound/AudioFxParam.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ReverbParamNw; }

// The settings that a sead::AudioFxNwReverb takes.
// 0x4 bytes, as far as is known
class sead::ReverbParamNw : public sead::AudioFxParam
{
public:
    SEAD_RTTI_OVERRIDE(sead::ReverbParamNw, sead::AudioFxParam);
};
