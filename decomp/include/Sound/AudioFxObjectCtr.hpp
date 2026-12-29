#pragma once

#include "Sound/AudioFxKind.hpp"
#include "Sound/AudioFxObject.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class AudioFxObjectCtr; }
namespace sead { class AudioFxParam; }
namespace sead { class Heap; }

// An effect on one of the two buses; its kind says whether the DSP or the program calculates it.
// 0x20 bytes
class sead::AudioFxObjectCtr : public sead::AudioFxObject
{
public:
    SEAD_RTTI_OVERRIDE(sead::AudioFxObjectCtr, sead::AudioFxObject);
    AudioFxObjectCtr(); // 0010B85C
    bool create(AudioFxKind kind, sead::AudioFxParam* param, sead::Heap* heap); // 00493800

    AudioFxKind mKind; // 18
    u8 unk19[0x3];
    s32 unk1C; // 1C
};
