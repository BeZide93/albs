#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;

// A statue that shows the item that is needed.
// 0x440 bytes
class MojStatueHint : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojStatueHint, Actor);
    MojStatueHint(ActorParam* param); // 00240B00
    ~MojStatueHint(); // 00240F28
    virtual void calc(); // 00240AFC v1C
    virtual bool isInRange(); // 00240AF8 v34

    ActorModel* mBaseModel; // 40C
    ActorModel* mItemModel; // 410
    CollisionShape* mShape; // 414
    CollisionBody* mBody; // 418
    s32 mAngleX; // 41C
    sead::FixedSafeString<20> mItemModelName; // 420
};
