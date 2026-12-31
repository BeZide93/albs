#pragma once

#include "Actor/Object/MojSwitchTileBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x5bc bytes
class MojSwitchTileEastOctagon : public MojSwitchTileBase
{
public:
    MojSwitchTileEastOctagon(ActorParam* param) : MojSwitchTileBase(param) {}
    SEAD_RTTI_OVERRIDE(MojSwitchTileEastOctagon, MojSwitchTileBase);
    ~MojSwitchTileEastOctagon(); // 003B4FA4

};
