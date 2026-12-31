#pragma once

#include "Actor/Object/MojSwitchTileBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x5bc bytes
class MojSwitchTileSandOctagon : public MojSwitchTileBase
{
public:
    MojSwitchTileSandOctagon(ActorParam* param) : MojSwitchTileBase(param) {}
    SEAD_RTTI_OVERRIDE(MojSwitchTileSandOctagon, MojSwitchTileBase);
    ~MojSwitchTileSandOctagon(); // 003B4FA8

};
