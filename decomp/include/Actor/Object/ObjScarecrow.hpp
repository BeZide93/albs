#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjScarecrowDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class Collider;
class CollisionShape;
class ContactInfo;
class HitInfo;
class ObjScarecrow;
struct S_001D8984;
struct S_001D8CC4_2C;
struct S_ObjScarecrow_414;
class Shadow;

// 0x28 bytes, as far as is known
struct S_001D8984
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x4];
    u8 unk1C; // 1C
    u8 unk1D[0x9];
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x4 bytes, as far as is known
struct S_ObjScarecrow_414
{
    u8 unk0[0x4];
};

// 0x2 bytes, as far as is known
struct S_001D8CC4_2C
{
    u8 unk0[0x1];
    u8 unk1; // 1
};

// A scarecrow that swings when it is hit and falls apart after ten hits. A bird may sit on it.
// 0x4a0 bytes
class ObjScarecrow : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Reaction = 1,
        cState_FireReaction = 2,
        cState_Die = 3,
    };

    SEAD_RTTI_OVERRIDE(ObjScarecrow, Actor);
    ObjScarecrow(ActorParam* param); // 001D941C
    ~ObjScarecrow(); // 001D9C4C
    virtual void calc(); // 001D91D8 v1C
    virtual void postCalc(s32 result); // 001D88C4 v20
    void playAnim(s32 anim, f32 speed); // 001D87DC
    bool onContact(ContactInfo* contact); // 001D8968
    void enterWait(); // 001D8984
    void updateModel(); // 001D8BF4
    bool filterContact(ContactInfo* contact); // 001D8CC4
    void updateBird(); // 001D8E70
    void findBird(); // 001D8F9C
    void executeWait(); // 001D9418
    void enterReaction(); // 001D8D78
    void executeReaction(); // 001D89CC
    void enterFireReaction(); // 001D9190
    void executeFireReaction(); // 001D8D00
    void enterDie(); // 001D8910
    void executeDie(); // 001D935C
    void setColor(bool isNormal); // 001D90EC

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    StateMachine<ObjScarecrow> mStateMachine; // 414
    s32 mBirdId; // 438
    HitInfo* mHitInfo; // 43C
    ObjScarecrowDelegate mOwnContactDelegate; // 440
    ObjScarecrowDelegate mFilterDelegate; // 450
    CollisionShape* mShape; // 460
    Collider* mCollider; // 464
    Shadow* mShadow; // 468
    sead::Vector3f mBirdOffset; // 46C
    f32 mAlpha; // 478
    f32 mSwingSize; // 47C
    s32 mNoHitTimer; // 480
    s32 mSwingAngle; // 484
    s32 mAngleX; // 488
    s32 mAngleZ; // 48C
    Timer mHitCounter; // 490
    bool mIsColorNormal; // 49C
    bool mHasSearchedBird; // 49D
    bool mHasFlag; // 49E
    bool mIsHitIgnored; // 49F
};

extern s32 cActorId_ObjLittleBird;
