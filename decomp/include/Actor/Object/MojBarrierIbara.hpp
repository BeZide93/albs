#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorModel;
class ActorParam;
class Animator;

// A barrier of thorns.
// 0x414 bytes
class MojBarrierIbara : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojBarrierIbara, Actor);
    MojBarrierIbara(ActorParam* param); // 002C5590
    ~MojBarrierIbara(); // 002C573C
    virtual void calc(); // 002C5548 v1C

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
};
