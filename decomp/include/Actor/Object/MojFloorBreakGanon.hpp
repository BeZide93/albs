#pragma once

#include "Actor/Object/MojFloorBreakBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x438 bytes
class MojFloorBreakGanon : public MojFloorBreakBase
{
public:
    MojFloorBreakGanon(ActorParam* param, bool hasBrokenBody) : MojFloorBreakBase(param, hasBrokenBody) {}
    SEAD_RTTI_OVERRIDE(MojFloorBreakGanon, MojFloorBreakBase);
    ~MojFloorBreakGanon(); // 0035AD74

};
