#pragma once

#include "Actor/Object/MojCandleBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x438 bytes
class MojCandleWall : public MojCandleBase
{
public:
    SEAD_RTTI_OVERRIDE(MojCandleWall, MojCandleBase);
    MojCandleWall(ActorParam* param); // 0023DB44
    ~MojCandleWall(); // 0023DCBC

    sead::FixedSafeString<20> mWallModelName; // 418
};
