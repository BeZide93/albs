#pragma once

#include "Actor/AreaSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x424 bytes
class AreaSwitchSphere : public AreaSwitchBase
{
public:
    AreaSwitchSphere(ActorParam* param) : AreaSwitchBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaSwitchSphere, AreaSwitchBase);
    ~AreaSwitchSphere(); // 002E1178

};
