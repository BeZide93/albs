#pragma once

#include "Actor/AreaSwitchBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x424 bytes
class AreaSwitchCube : public AreaSwitchBase
{
public:
    AreaSwitchCube(ActorParam* param) : AreaSwitchBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaSwitchCube, AreaSwitchBase);
    ~AreaSwitchCube(); // 00261540

};
