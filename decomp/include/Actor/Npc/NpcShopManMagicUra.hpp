#pragma once

#include "Actor/Npc/NpcShopManMagicCommon.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;
class NpcAnimEntry;
class NpcParam;

// 0x9ec bytes
class NpcShopManMagicUra : public NpcShopManMagicCommon
{
public:
    SEAD_RTTI_OVERRIDE(NpcShopManMagicUra, NpcShopManMagicCommon);
    NpcShopManMagicUra(ActorParam* param); // 0035DEFC
    ~NpcShopManMagicUra(); // 0035DFC4

};

extern NpcAnimEntry sNpcShopManMagicAnimTable[3];
extern NpcParam sNpcShopManMagicUraParam;
