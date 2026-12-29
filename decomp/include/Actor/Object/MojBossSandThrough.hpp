#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;

// 0x418 bytes
class MojBossSandThrough : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojBossSandThrough, Actor);
    MojBossSandThrough(ActorParam* param); // 0035A3B8
    ~MojBossSandThrough(); // 0035A628
    virtual void postCalc(s32 result); // 0035A320 v20
    virtual bool isInRange(); // 0035A388 v34

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    CollisionBody* mCollisionBody; // 414
};
