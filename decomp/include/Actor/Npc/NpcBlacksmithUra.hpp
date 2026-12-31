#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// 0x98c bytes
class NpcBlacksmithUra : public NpcStandard
{
public:
    NpcBlacksmithUra();
    SEAD_RTTI_OVERRIDE(NpcBlacksmithUra, NpcStandard);
    ~NpcBlacksmithUra(); // 0030E1CC
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 0030E120 v58

};
