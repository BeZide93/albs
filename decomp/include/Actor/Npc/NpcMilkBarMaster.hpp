#pragma once

#include "Actor/Npc/NpcMilkBarMasterBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x98c bytes
class NpcMilkBarMaster : public NpcMilkBarMasterBase
{
public:
    NpcMilkBarMaster(ActorParam* param) : NpcMilkBarMasterBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcMilkBarMaster, NpcMilkBarMasterBase);
    ~NpcMilkBarMaster(); // 0030FA24

};
