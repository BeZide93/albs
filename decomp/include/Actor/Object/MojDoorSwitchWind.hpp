#pragma once

#include "Actor/Object/MojDoorSwitchOpenBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4f4 bytes
class MojDoorSwitchWind : public MojDoorSwitchOpenBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorSwitchWind, MojDoorSwitchOpenBase);
    MojDoorSwitchWind(ActorParam* param); // 00333C10
    ~MojDoorSwitchWind(); // 00333E44

};
