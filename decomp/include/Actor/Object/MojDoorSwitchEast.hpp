#pragma once

#include "Actor/Object/MojDoorSwitchOpenBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4f4 bytes
class MojDoorSwitchEast : public MojDoorSwitchOpenBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorSwitchEast, MojDoorSwitchOpenBase);
    MojDoorSwitchEast(ActorParam* param); // 00333984
    ~MojDoorSwitchEast(); // 00333BE8

};
