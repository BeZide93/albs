#pragma once

#include "Actor/Object/MojDoorSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x51c bytes
class MojDoorSwitchGanon : public MojDoorSwitchBase
{
public:
    MojDoorSwitchGanon(ActorParam* param) : MojDoorSwitchBase(param) {}
    SEAD_RTTI_OVERRIDE(MojDoorSwitchGanon, MojDoorSwitchBase);
    ~MojDoorSwitchGanon(); // 0035AD4C
    virtual void calc(); // 0035AC8C v1C

};
