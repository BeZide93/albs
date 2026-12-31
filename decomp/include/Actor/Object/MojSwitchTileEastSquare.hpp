#pragma once

#include "Actor/Object/MojSwitchTileBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x5bc bytes
class MojSwitchTileEastSquare : public MojSwitchTileBase
{
public:
    MojSwitchTileEastSquare(ActorParam* param) : MojSwitchTileBase(param) {}
    SEAD_RTTI_OVERRIDE(MojSwitchTileEastSquare, MojSwitchTileBase);
    ~MojSwitchTileEastSquare(); // 003ACDD4

};
