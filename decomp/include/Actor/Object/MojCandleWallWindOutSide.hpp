#pragma once

#include "Actor/Object/MojCandleBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x418 bytes
class MojCandleWallWindOutSide : public MojCandleBase
{
public:
    MojCandleWallWindOutSide(ActorParam* param) : MojCandleBase(param) {}
    SEAD_RTTI_OVERRIDE(MojCandleWallWindOutSide, MojCandleBase);
    ~MojCandleWallWindOutSide(); // 003B4FA0

};
