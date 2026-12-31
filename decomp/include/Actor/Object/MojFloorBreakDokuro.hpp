#pragma once

#include "Actor/Object/MojFloorBreakBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x438 bytes
class MojFloorBreakDokuro : public MojFloorBreakBase
{
public:
    MojFloorBreakDokuro(ActorParam* param, bool hasBrokenBody) : MojFloorBreakBase(param, hasBrokenBody) {}
    SEAD_RTTI_OVERRIDE(MojFloorBreakDokuro, MojFloorBreakBase);
    ~MojFloorBreakDokuro(); // 00371D68

};
