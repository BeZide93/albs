#pragma once

#include "Actor/Object/MojFloorBreakBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x438 bytes
class MojFloorBreakWater : public MojFloorBreakBase
{
public:
    MojFloorBreakWater(ActorParam* param, bool hasBrokenBody) : MojFloorBreakBase(param, hasBrokenBody) {}
    SEAD_RTTI_OVERRIDE(MojFloorBreakWater, MojFloorBreakBase);
    ~MojFloorBreakWater(); // 0035AD78

};
