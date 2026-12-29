#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcMediumGanon : public NpcStandard
{
public:
    NpcMediumGanon(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcMediumGanon, NpcStandard);
    ~NpcMediumGanon(); // 00283CF0
    virtual void initJoints(); // 00283C88 v94

};
