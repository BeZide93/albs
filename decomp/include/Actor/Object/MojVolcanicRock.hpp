#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojVolcanicRockDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MojVolcanicRock;

// A rock that only the hammer, a bomb or a volcanic bomb breaks; some hold rupees.
// 0x43c bytes
class MojVolcanicRock : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojVolcanicRock, Actor);
    MojVolcanicRock(ActorParam* param); // 002CAED0
    ~MojVolcanicRock(); // 002CB0B8
    virtual void calc(); // 002CAD88 v1C
    void breakApart(); // 002CABDC
    bool onHit(ContactInfo* contact); // 002CACF0

    ActorModel* mModel; // 40C
    CollisionShape* mShape; // 410
    CollisionBody* mCollisionBody; // 414
    HitInfo* mHit; // 418
    MojVolcanicRockDelegate mHitDelegate; // 41C
    xlink::HandleELink mTwinkleEffect; // 42C
    s32 mRecoilTimer; // 434
    bool mHasTwinkled; // 438
    u8 unk439[0x3];
};

void spawnBombRupees(sead::Vector3f* position); // 002CA950
