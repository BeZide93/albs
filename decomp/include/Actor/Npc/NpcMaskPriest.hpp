#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class NpcAnimEntry;

// 0x98c bytes
class NpcMaskPriest : public NpcStandard
{
public:
    NpcMaskPriest(ActorParam* param, u8 animNum, NpcAnimEntry* animTable, s8 runAnim) : NpcStandard(param, animNum, animTable, runAnim) {}
    SEAD_RTTI_OVERRIDE(NpcMaskPriest, NpcStandard);
    ~NpcMaskPriest(); // 002443F8
    virtual void init(); // 002443C0 v14

};
