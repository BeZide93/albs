#pragma once

#include "Actor/Object/MojJumpStandBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4cc bytes
class MojJumpStandL : public MojJumpStandBase
{
public:
    MojJumpStandL(ActorParam* param) : MojJumpStandBase(param) {}
    SEAD_RTTI_OVERRIDE(MojJumpStandL, MojJumpStandBase);
    ~MojJumpStandL(); // 002400F8

};
