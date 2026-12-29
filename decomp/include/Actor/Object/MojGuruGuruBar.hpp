#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojGuruGuruBarContactDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShapeCapsule;
class CollisionShapeOrientedBox;
class ContactInfo;
class HitInfo;
class MojGuruGuruBar;
class RateEase;
struct S_0027D5D8_34;
struct S_MojGuruGuruBar_40C;
struct S_MojGuruGuruBar_434;
struct S_MojGuruGuruBar_570;
struct S_MojGuruGuruBar_59C;

// 0x4 bytes, as far as is known
struct S_MojGuruGuruBar_40C
{
    u8 unk0[0x4];
};

// A rate between two values that moves by a step each frame.
// 0x1c bytes, as far as is known
class RateEase
{
public:
    f32 mStart; // 0
    f32 mEnd; // 4
    f32 mStep; // 8
    f32 mRate; // C
    f32 mValue; // 10
    u8 unk14[0x8];
};

// 0x62 bytes, as far as is known
struct S_MojGuruGuruBar_570
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x4 bytes, as far as is known
struct S_MojGuruGuruBar_434
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojGuruGuruBar_59C
{
    u8 unk0[0x4];
};

// 0x6 bytes, as far as is known
struct S_0027D5D8_34
{
    u8 unk0[0x4];
    u16 unk4; // 4
};

// A turning bar of flames in a dungeon. The tornado rod blows the flames low; the ice rod stops the bar for 180 frames.
// 0x5c0 bytes
class MojGuruGuruBar : public Actor
{
public:
    enum State {
        cState_Stop = 0,
        cState_TimerStop = 1,
        cState_Move = 2,
    };

    SEAD_RTTI_OVERRIDE(MojGuruGuruBar, Actor);
    MojGuruGuruBar(ActorParam* param); // 0027D79C
    ~MojGuruGuruBar(); // 0027E098
    virtual void calc(); // 0027D464 v1C
    virtual void postCalc(s32 result); // 0027CCD4 v20
    void updateTransform(); // 0027CDD4
    void enterStop(); // 0027CFD4
    void updateShape(); // 0027D144
    void checkHits(); // 0027D288
    void executeStop(); // 0027D750
    void enterTimerStop(); // 0027D284
    void executeTimerStop(); // 0027D0E4
    void enterMove(); // 0027CFB8
    void executeMove(); // 0027D684
    void initSpeed(); // 0027CFD8
    bool onHit(ContactInfo* contact); // 0027CCB8
    bool filterFireContact(ContactInfo* contact); // 0027D5D8

    StateMachine<MojGuruGuruBar> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Timer mTimer; // 434
    MojGuruGuruBarContactDelegate unk440; // 440
    Collider unk450; // 450
    MojGuruGuruBarContactDelegate mHitDelegate; // 4B4
    HitInfo* mHitInfo; // 4C4
    CollisionBody mCollisionBody; // 4C8
    xlink::HandleELink mFireEffects[12]; // 510
    Collider* mCollider; // 570
    CollisionShapeCapsule* mShape; // 574
    MojGuruGuruBarContactDelegate* mFireDelegate; // 578
    f32 mFireRate; // 57C
    f32 unk580; // 580
    CollisionShapeOrientedBox* mBaseShape; // 584
    bool mTurnsLeft; // 588
    u8 unk589[0x3];
    s32 mFireNum; // 58C
    s32 mStopFrames; // 590
    s32 mSpeed; // 594
    bool mHasFlag; // 598
    bool mHasStopTimer; // 599
    u8 unk59A[0x2];
    Timer mStopTimer; // 59C
    s32 mBarAngle; // 5A8
    RateEase* mSpeedEase; // 5AC
    Timer mFreezeTimer; // 5B0
    bool mIsFrozen; // 5BC
    bool mIsFireFaded; // 5BD
    u8 unk5BE[0x2];
};
