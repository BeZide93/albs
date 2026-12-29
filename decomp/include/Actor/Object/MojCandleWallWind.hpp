#pragma once

#include "Actor/Object/MojCandleBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x418 bytes
class MojCandleWallWind : public MojCandleBase
{
public:
    MojCandleWallWind(ActorParam* param) : MojCandleBase(param) {}
    SEAD_RTTI_OVERRIDE(MojCandleWallWind, MojCandleBase);
    ~MojCandleWallWind(); // 00331110

};
