#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x98c bytes
class NpcDwarf : public NpcStandard
{
public:
    NpcDwarf();
    SEAD_RTTI_OVERRIDE(NpcDwarf, NpcStandard);
    ~NpcDwarf(); // 004D9D60

};
