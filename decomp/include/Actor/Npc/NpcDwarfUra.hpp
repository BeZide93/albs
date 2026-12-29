#pragma once

#include "Actor/Npc/NpcStandardTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x98c bytes
class NpcDwarfUra : public NpcStandard
{
public:
    NpcDwarfUra();
    SEAD_RTTI_OVERRIDE(NpcDwarfUra, NpcStandard);
    ~NpcDwarfUra(); // 0017DD98

};
