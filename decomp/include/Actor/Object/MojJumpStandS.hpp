#pragma once

#include "Actor/Object/MojJumpStandBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4cc bytes
class MojJumpStandS : public MojJumpStandBase
{
public:
    MojJumpStandS(ActorParam* param) : MojJumpStandBase(param) {}
    SEAD_RTTI_OVERRIDE(MojJumpStandS, MojJumpStandBase);
    ~MojJumpStandS(); // 002400FC

};
