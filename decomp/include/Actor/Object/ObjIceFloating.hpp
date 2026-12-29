#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjIceFloatingDelegate.hpp"
#include "Actor/Object/ObjIceFloatingTouchDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class ObjIceFloating;
struct S_00287740;

// 0x4 bytes, as far as is known
struct S_00287740
{
    s32 unk0; // 0
};

// The ice floe that the ice rod makes on water or lava; it shrinks and melts after a while.
// 0x450 bytes
class ObjIceFloating : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjIceFloating, Actor);
    ObjIceFloating(ActorParam* param); // 00287A3C
    ~ObjIceFloating(); // 00287D20
    virtual void calc(); // 0028787C v1C
    void updateModel(); // 0028765C
    void onTouch(s32* actorId, bool isTouching); // 00287740
    bool onHit(ContactInfo* contact); // 002879C8
    static void create(sead::Vector3f* position, s32 isLv2); // 002877C4

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    bool mIsLv2; // 414
    bool mIsMelting; // 415
    u8 unk416[0x2];
    f32 mRadius; // 418
    f32 mFramesLeft; // 41C
    s32 mShrinkFrames; // 420
    bool mHasBody; // 424
    bool mIsBodyRemoved; // 425
    u8 unk426[0x2];
    CollisionBody* mBody; // 428
    CollisionShape* mShape; // 42C
    ObjIceFloatingDelegate mHitDelegate; // 430
    ObjIceFloatingTouchDelegate mTouchDelegate; // 440
};
