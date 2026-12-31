#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcMobWomanUra : public NpcStandard
{
public:
    NpcMobWomanUra(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcMobWomanUra, NpcStandard);
    ~NpcMobWomanUra(); // 00283CFC

};
