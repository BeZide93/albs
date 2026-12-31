#pragma once

#include "Actor/Object/MojSwitchTileBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x5bc bytes
class MojSwitchTileHagureOctagon : public MojSwitchTileBase
{
public:
    MojSwitchTileHagureOctagon(ActorParam* param) : MojSwitchTileBase(param) {}
    SEAD_RTTI_OVERRIDE(MojSwitchTileHagureOctagon, MojSwitchTileBase);
    ~MojSwitchTileHagureOctagon(); // 003C010C

};
