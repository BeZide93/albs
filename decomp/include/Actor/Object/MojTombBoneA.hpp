#pragma once

#include "Actor/Object/MojTombBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x550 bytes
class MojTombBoneA : public MojTombBase
{
public:
    MojTombBoneA(ActorParam* param) : MojTombBase(param) {}
    SEAD_RTTI_OVERRIDE(MojTombBoneA, MojTombBase);
    ~MojTombBoneA(); // 001C6064

};
