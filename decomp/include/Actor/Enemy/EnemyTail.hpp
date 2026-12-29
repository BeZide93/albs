#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyTailDelegate.hpp"
#include "Actor/Enemy/EnemyTailTrailPoint.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ContactInfo;
class EnemyParam;
class EnemyTail;
class EnemyTailSegment;
struct S_C_006EE158_8BC;
struct S_C_006EE158_A6C;
struct S_C_006EE158_A70;
class Shadow;

// 0x4 bytes, as far as is known
struct S_C_006EE158_A70
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006EE158_A6C
{
    u8 unk0[0x4];
};

// One of the two parts behind an EnemyTail's head.
// 0x18 bytes, as far as is known
class EnemyTailSegment
{
public:
    EnemyTailSegment(); // 00501C38

    sead::Vector3f mPosition; // 0
    ActorModel* mModel; // C
    Shadow* mShadow; // 10
    s32 mAngle; // 14
};

// 0x4 bytes, as far as is known
struct S_C_006EE158_8BC
{
    u8 unk0[0x4];
};

// A small Moldorm: a head whose two tail segments follow the way it took.
// 0xa8c bytes
class EnemyTail : public EnemyBase
{
public:
    enum State {
        cState_Move = 0,
        cState_Reaction = 1,
        cState_Die = 2,
    };

    SEAD_RTTI_OVERRIDE(EnemyTail, EnemyBase);
    EnemyTail(ActorParam* param); // 00502204
    ~EnemyTail(); // 005026E8
    virtual void init(); // 005017D0 v14
    virtual void calc(); // 00501C44 v1C
    virtual void postCalc(s32 result); // 00501528 v20
    void exitDie(s32 next); // 00501544
    void enterDie(); // 00501548
    void exitMove(s32 next); // 00501784
    void enterMove(); // 00501788
    void executeReaction(); // 00501798
    void updateSegments(bool isStill); // 005017EC
    void exitReaction(s32 next); // 00501C24
    void enterReaction(); // 00501C28
    void executeDie(); // 00501D40
    void executeMove(); // 00501F2C
    void createSegments(); // 00501568
    bool onCollide(ContactInfo* contact); // 00501D50

    StateMachine<EnemyTail> mStateMachine; // 8BC
    EnemyTailDelegate mCollideDelegate; // 8E0
    Shadow* mHeadShadow; // 8F0
    EnemyTailSegment mSegments[2]; // 8F4
    EnemyTailTrailPoint mTrail[16]; // 924
    s32 mWallAngleSum; // A64
    u8 mWallContactNum; // A68
    u8 unkA69[0x3];
    s32 mTrailIndex; // A6C
    s32 mTrailHeightIndex; // A70
    bool mWasKnockedBack; // A74
    u8 unkA75[0x3];
    sead::Vector3f mLastPosition; // A78
    s32 mTurnSpeed; // A84
    s32 mTurnFrames; // A88
};

extern EnemyParam sEnemyTailParam;
