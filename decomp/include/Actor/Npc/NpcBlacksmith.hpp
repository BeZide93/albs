#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// Forges the Master Sword once the player has brought enough ore.
// 0x98c bytes
class NpcBlacksmith : public NpcStandard
{
public:
    NpcBlacksmith(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcBlacksmith, NpcStandard);
    ~NpcBlacksmith(); // 00243E80
    virtual bool updateTalkAction(s32 action); // 00243D64 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 00243DA8 v58

};
