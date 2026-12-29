#pragma once

#include "Actor/Object/MojFanBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x450 bytes
class MojOutFanS : public MojFanBase
{
public:
    MojOutFanS(ActorParam* param) : MojFanBase(param) {}
    SEAD_RTTI_OVERRIDE(MojOutFanS, MojFanBase);
    ~MojOutFanS(); // 0013B01C

};
