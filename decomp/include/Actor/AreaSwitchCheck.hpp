#pragma once

#include "Actor/AreaSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Works only while its second flag is on, and can run a command for the sound when the player comes in.
// 0x428 bytes
class AreaSwitchCheck : public AreaSwitchBase
{
public:
    AreaSwitchCheck(ActorParam* param) : AreaSwitchBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaSwitchCheck, AreaSwitchBase);
    ~AreaSwitchCheck(); // 0029F944
    virtual void calc(); // 0029F8FC v1C
    virtual bool onPlayerTouch(); // 0029F88C v4C

    s16 mSoundKind; // 424
    u16 mSoundParam; // 426
};
