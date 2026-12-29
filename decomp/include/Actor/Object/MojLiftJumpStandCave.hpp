#pragma once

#include "Actor/Object/MojJumpStandBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4cc bytes
class MojLiftJumpStandCave : public MojJumpStandBase
{
public:
    MojLiftJumpStandCave(ActorParam* param) : MojJumpStandBase(param) {}
    SEAD_RTTI_OVERRIDE(MojLiftJumpStandCave, MojJumpStandBase);
    ~MojLiftJumpStandCave(); // 00388344

};
