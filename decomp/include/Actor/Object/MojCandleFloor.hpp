#pragma once

#include "Actor/Object/MojCandleBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x438 bytes
class MojCandleFloor : public MojCandleBase
{
public:
    SEAD_RTTI_OVERRIDE(MojCandleFloor, MojCandleBase);
    MojCandleFloor(ActorParam* param); // 0027C948
    ~MojCandleFloor(); // 0027CAC0

    sead::FixedSafeString<20> mFloorModelName; // 418
};
