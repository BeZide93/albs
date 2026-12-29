#pragma once

#include "Actor/Npc/NpcMilkBarMasterBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x98c bytes
class NpcMilkBarMasterUra : public NpcMilkBarMasterBase
{
public:
    NpcMilkBarMasterUra(ActorParam* param) : NpcMilkBarMasterBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcMilkBarMasterUra, NpcMilkBarMasterBase);
    ~NpcMilkBarMasterUra(); // 00373AFC

};
