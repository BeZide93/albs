#pragma once

#include "Actor/AreaSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x424 bytes
class AreaSwitchCylinder : public AreaSwitchBase
{
public:
    AreaSwitchCylinder(ActorParam* param) : AreaSwitchBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaSwitchCylinder, AreaSwitchBase);
    ~AreaSwitchCylinder(); // 0034CC40

};
