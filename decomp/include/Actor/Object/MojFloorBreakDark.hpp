#pragma once

#include "Actor/Object/MojFloorBreakBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x438 bytes
class MojFloorBreakDark : public MojFloorBreakBase
{
public:
    MojFloorBreakDark(ActorParam* param, bool hasBrokenBody) : MojFloorBreakBase(param, hasBrokenBody) {}
    SEAD_RTTI_OVERRIDE(MojFloorBreakDark, MojFloorBreakBase);
    ~MojFloorBreakDark(); // 00334448

};
