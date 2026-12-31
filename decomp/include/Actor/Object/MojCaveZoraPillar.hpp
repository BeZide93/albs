#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;

// 0x414 bytes
class MojCaveZoraPillar : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojCaveZoraPillar, Actor);
    MojCaveZoraPillar(ActorParam* param); // 003313C4
    ~MojCaveZoraPillar(); // 003314F4
    virtual void calc(); // 003313C0 v1C
    void updateCollisionBody(); // 00331114

    ActorModel* mModel; // 40C
    CollisionBody* mCollisionBody; // 410
};
