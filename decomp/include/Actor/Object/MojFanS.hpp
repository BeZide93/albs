#pragma once

#include "Actor/Object/MojFanBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x450 bytes
class MojFanS : public MojFanBase
{
public:
    MojFanS(ActorParam* param) : MojFanBase(param) {}
    SEAD_RTTI_OVERRIDE(MojFanS, MojFanBase);
    ~MojFanS(); // 004BB0BC

};
