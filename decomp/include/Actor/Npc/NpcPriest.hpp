#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// The priest of the sanctuary.
// 0x98c bytes
class NpcPriest : public NpcStandard
{
public:
    NpcPriest();
    SEAD_RTTI_OVERRIDE(NpcPriest, NpcStandard);
    ~NpcPriest(); // 00510270

};
