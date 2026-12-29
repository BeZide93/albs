#pragma once

#include "Actor/Object/MojSwitchTileBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x5bc bytes
class MojSwitchTileGanonOctagon : public MojSwitchTileBase
{
public:
    MojSwitchTileGanonOctagon(ActorParam* param) : MojSwitchTileBase(param) {}
    SEAD_RTTI_OVERRIDE(MojSwitchTileGanonOctagon, MojSwitchTileBase);
    ~MojSwitchTileGanonOctagon(); // 003BB67C

};
