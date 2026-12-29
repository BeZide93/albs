#pragma once

#include "Actor/Object/MojFloorBreakBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x438 bytes
class MojFloorBreakHera : public MojFloorBreakBase
{
public:
    MojFloorBreakHera(ActorParam* param, bool hasBrokenBody) : MojFloorBreakBase(param, hasBrokenBody) {}
    SEAD_RTTI_OVERRIDE(MojFloorBreakHera, MojFloorBreakBase);
    ~MojFloorBreakHera(); // 0033444C

};
