#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcShopManGoldenBee : public NpcStandard
{
public:
    NpcShopManGoldenBee(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcShopManGoldenBee, NpcStandard);
    ~NpcShopManGoldenBee(); // 00373BA4
    virtual bool updateTalkAction(s32 action); // 00373B78 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 00373B80 v58

};
