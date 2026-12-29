#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojBlockBoundDelegate.hpp"
#include "Actor/Object/MojBlockBoundTouchDelegate.hpp"
#include "Collision/Collider.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MojBlockBound;
struct S_004F9408_;

// 0xc bytes, as far as is known
struct S_004F9408_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// A block that throws back whoever dashes or hits against it.
// 0x4b8 bytes
class MojBlockBound : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojBlockBound, Actor);
    MojBlockBound(ActorParam* param); // 0023D784
    ~MojBlockBound(); // 0023DB18
    virtual void calc(); // 0023D4E8 v1C
    void playBound(bool restarts); // 0023D2BC
    void updateModel(); // 0023D3A0
    void onTouch(s32* actorId, bool isTouching); // 0023D438
    bool onPlayerHit(ContactInfo* contact); // 0023D688
    bool onHit(ContactInfo* contact); // 0023D6BC

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    CollisionBody* mBody; // 414
    Collider mCollider; // 418
    CollisionShape* mShape; // 47C
    HitInfo* mHitInfo; // 480
    MojBlockBoundDelegate mHitDelegate; // 484
    MojBlockBoundDelegate mPlayerHitDelegate; // 494
    MojBlockBoundTouchDelegate mTouchDelegate; // 4A4
    f32 mShapeOffsetY; // 4B4
};

extern sead::SafeString sMojBlockBoundAnimNames[1];
