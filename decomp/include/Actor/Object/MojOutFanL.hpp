#pragma once

#include "Actor/Object/MojFanBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x450 bytes
class MojOutFanL : public MojFanBase
{
public:
    MojOutFanL(ActorParam* param) : MojFanBase(param) {}
    SEAD_RTTI_OVERRIDE(MojOutFanL, MojFanBase);
    ~MojOutFanL(); // 0013B018

};
