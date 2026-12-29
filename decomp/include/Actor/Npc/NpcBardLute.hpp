#pragma once

#include "Actor/Npc/NpcBardBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x9a4 bytes
class NpcBardLute : public NpcBardBase
{
public:
    NpcBardLute(ActorParam* param) : NpcBardBase(param) {}
    SEAD_RTTI_OVERRIDE(NpcBardLute, NpcBardBase);
    ~NpcBardLute(); // 0017B2F4

};
