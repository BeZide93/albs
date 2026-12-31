#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x410 bytes
class MojTrialModel : public Actor
{
public:
    MojTrialModel(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(MojTrialModel, Actor);
    ~MojTrialModel(); // 00241D1C

    u8 unk40C[0x4];
};
