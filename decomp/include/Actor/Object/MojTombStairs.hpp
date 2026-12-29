#pragma once

#include "Actor/Object/MojTombBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x550 bytes
class MojTombStairs : public MojTombBase
{
public:
    MojTombStairs(ActorParam* param) : MojTombBase(param) {}
    SEAD_RTTI_OVERRIDE(MojTombStairs, MojTombBase);
    ~MojTombStairs(); // 00241CF4

};
