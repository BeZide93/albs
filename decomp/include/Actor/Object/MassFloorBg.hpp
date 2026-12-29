#pragma once

#include "Actor/ActorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// The solid boxes for the blocks of a floor; it has no model.
// 0x320 bytes
class MassFloorBg : public ActorBase
{
public:
    SEAD_RTTI_OVERRIDE(MassFloorBg, ActorBase);
    MassFloorBg(ActorParam* param); // 0016F250
    ~MassFloorBg(); // 004ED120

};
