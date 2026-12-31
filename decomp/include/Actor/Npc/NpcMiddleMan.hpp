#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcMiddleMan : public NpcStandard
{
public:
    NpcMiddleMan(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcMiddleMan, NpcStandard);
    ~NpcMiddleMan(); // 001CC22C

};
