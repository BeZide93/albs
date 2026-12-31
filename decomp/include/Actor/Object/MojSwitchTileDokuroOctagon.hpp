#pragma once

#include "Actor/Object/MojSwitchTileBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x5bc bytes
class MojSwitchTileDokuroOctagon : public MojSwitchTileBase
{
public:
    MojSwitchTileDokuroOctagon(ActorParam* param) : MojSwitchTileBase(param) {}
    SEAD_RTTI_OVERRIDE(MojSwitchTileDokuroOctagon, MojSwitchTileBase);
    ~MojSwitchTileDokuroOctagon(); // 003C0108

};
