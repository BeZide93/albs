#pragma once

#include "Actor/Npc/NpcBardBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9a4 bytes
class NpcBard : public NpcBardBase
{
public:
    NpcBard(ActorParam* param) : NpcBardBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcBard, NpcBardBase);
    ~NpcBard(); // 004BC4D4

};
