#pragma once

#include "Actor/Object/MojTombBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x550 bytes
class MojTombNormal : public MojTombBase
{
public:
    MojTombNormal(ActorParam* param) : MojTombBase(param) {}
    SEAD_RTTI_OVERRIDE(MojTombNormal, MojTombBase);
    ~MojTombNormal(); // 00241CCC

};
