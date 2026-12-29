#pragma once

#include "Actor/Object/MojCandleBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x418 bytes
class MojCandleFloorHyrule : public MojCandleBase
{
public:
    MojCandleFloorHyrule(ActorParam* param) : MojCandleBase(param) {}
    SEAD_RTTI_OVERRIDE(MojCandleFloorHyrule, MojCandleBase);
    ~MojCandleFloorHyrule(); // 00388318

};
