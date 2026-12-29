#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;

// A candle on the floor or a wall, with a small body that can be run into.
// 0x418 bytes
class MojCandleBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojCandleBase, Actor);
    MojCandleBase(ActorParam* param); // 003310B8
    ~MojCandleBase(); // 0033110C
    virtual void calc(); // 003310B4 v1C
    virtual bool isInRange(); // 00331084 v34
    void addCollisionBody(f32 forward); // 00330F70

    ActorModel* mModel; // 40C
    CollisionShape* mShape; // 410
    CollisionBody* mCollisionBody; // 414
};

inline MojCandleBase::~MojCandleBase()
{

}
