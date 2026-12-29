#pragma once

#include "Actor/Object/MassRockContactDelegate.hpp"
#include "Actor/Object/MassRockRupeeState.hpp"
#include "Actor/Object/MassRockState.hpp"
#include "Actor/Object/MassRockTouchDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Types.hpp"

class Actor;
class ActorModel;
class CollisionShape;
class ConstantColorHook;
class ContactInfo;
class HitInfo;
class MassBlock;

// 0x118 bytes, as far as is known
class MassRockUnit
{
public:
    MassRockUnit(); // 004D5F10
    bool onHit(ContactInfo* contact); // 004D55BC
    void onTouch(s32* actorId, bool isTouching); // 004D55FC
    void remove(Actor* actor, MassBlock* block); // 004D5810
    bool onFloorContact(ContactInfo* contact); // 004D5EE8
    void updateRupees(Actor* actor, MassBlock* block, s32 a3); // 004D5A48

    MassRockState mState; // 0
    u8 unk1[0x7];
    ActorModel* mModel; // 8
    ActorModel* mHoleModel; // C
    ConstantColorHook* mColorHook; // 10
    CollisionShape* mShape; // 14
    Collider mCollider; // 18
    CollisionBody mCollisionBody; // 7C
    xlink::HandleELink mTwinkleEffect; // C4
    MassRockContactDelegate mFloorDelegate; // CC
    MassRockContactDelegate mHitDelegate; // DC
    MassRockTouchDelegate mTouchDelegate; // EC
    HitInfo* mHitInfo; // FC
    f32 mShakeRate; // 100
    s32 mShakeDirection; // 104
    s32 mShakeAngle; // 108
    MassRockRupeeState mRupeeState; // 10C
    u8 mRupeeNum; // 10D
    u8 mRupeeWaitFrames; // 10E
    bool mIsColliderAdded; // 10F
    bool mIsBombed; // 110
    bool mIsOnGrass; // 111
    bool mIsOnSnow; // 112
    u8 unk113[0x1];
    u16 mRupeeFrames; // 114
    u8 unk116[0x2];
};
