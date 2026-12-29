#pragma once

#include "Actor/Object/SwitchStepBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// Only the type that sead::DynamicCast knows MojSwitchTileBase by.
// 0x5bc bytes, as far as is known
class MojSwitchTileType : public SwitchStepBase
{
public:
    MojSwitchTileType(ActorParam* param) : SwitchStepBase(param) {}
    SEAD_RTTI_OVERRIDE(MojSwitchTileType, SwitchStepBase);
};
