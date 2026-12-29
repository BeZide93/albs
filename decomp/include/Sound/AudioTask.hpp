#pragma once

#include "System/CalculateTaskTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class AudioTask; }
namespace sead { class TaskConstructArg; }

// Nintendo's sead::AudioTask: runs the sound system once per frame.
// 0xc4 bytes
class sead::AudioTask : public sead::CalculateTask
{
public:
    SEAD_RTTI_OVERRIDE(sead::AudioTask, sead::CalculateTask);
    AudioTask(sead::TaskConstructArg* a1); // 004A08BC
    ~AudioTask(); // 004A0928
    virtual void prepare(); // 004A081C v28
    virtual void enter(); // 004A0818 v30
    virtual void exit(); // 004A07FC v34
    virtual void calc(); // 004A07E0 v58
    void setInstance(); // 004A07BC

    bool mIsInstance; // BC
    u8 unkBD[0x3];
    sead::SafeString* mInstanceName; // C0
};
