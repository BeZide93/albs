#pragma once

#include "Actor/Object/MojDoorSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x51c bytes
class MojDoorSwitch : public MojDoorSwitchBase
{
public:
    MojDoorSwitch(ActorParam* param) : MojDoorSwitchBase(param) {}
    SEAD_RTTI_OVERRIDE(MojDoorSwitch, MojDoorSwitchBase);
    ~MojDoorSwitch(); // 0023F7FC
    virtual void calc(); // 0023F73C v1C

};
