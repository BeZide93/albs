#pragma once

#include "Actor/Object/MojFanBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x450 bytes
class MojFanL : public MojFanBase
{
public:
    MojFanL(ActorParam* param) : MojFanBase(param) {}
    SEAD_RTTI_OVERRIDE(MojFanL, MojFanBase);
    ~MojFanL(); // 004BB0B8

};
