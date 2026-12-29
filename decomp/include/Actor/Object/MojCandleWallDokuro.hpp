#pragma once

#include "Actor/Object/MojCandleBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x418 bytes
class MojCandleWallDokuro : public MojCandleBase
{
public:
    MojCandleWallDokuro(ActorParam* param) : MojCandleBase(param) {}
    SEAD_RTTI_OVERRIDE(MojCandleWallDokuro, MojCandleBase);
    ~MojCandleWallDokuro(); // 00371588

};
