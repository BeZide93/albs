#pragma once

#include "Actor/Object/MojJumpStandBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4cc bytes
class MojLiftJumpStandL : public MojJumpStandBase
{
public:
    MojLiftJumpStandL(ActorParam* param) : MojJumpStandBase(param) {}
    SEAD_RTTI_OVERRIDE(MojLiftJumpStandL, MojJumpStandBase);
    ~MojLiftJumpStandL(); // 00334DB0

};
