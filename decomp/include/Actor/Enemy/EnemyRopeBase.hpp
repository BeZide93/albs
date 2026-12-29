#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyRopeType.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EaseOutAngle;
class EnemyDamage;
class EnemyParam;
class EnemyRopeBase;
class RandomSelector;
struct S_0021E0BC;
struct S_0021E104;
struct S_0021E104_8E4;
struct S_0021E344;
struct S_0021E578;
struct S_C_006D34FC_8BC;
struct S_C_006D34FC_A08;

// 0x4 bytes, as far as is known
struct S_C_006D34FC_A08
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D34FC_8BC
{
    u8 unk0[0x4];
};

// 0x5a0 bytes, as far as is known
struct S_0021E0BC
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0xa30 bytes, as far as is known
struct S_0021E104
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4d0];
    StateMachine<EnemyRopeBase> unk8BC; // 8BC
    u8 unk8E0; // 8E0
    u8 unk8E1[0x3];
    S_0021E104_8E4* unk8E4; // 8E4
    s32 unk8E8; // 8E8
    f32 unk8EC; // 8EC
    u8 unk8F0[0x11c];
    s32 unkA0C; // A0C
    s32 unkA10; // A10
    u8 unkA14[0x10];
    s32 unkA24; // A24
    u8 unkA28[0x4];
    u8 unkA2C; // A2C
    u8 unkA2D[0x3];
};

// 0x40c bytes, as far as is known
struct S_0021E344
{
    u8 unk0[0x3d0];
    S_003241A4_ unk3D0; // 3D0
    sead::Matrix34f unk3DC; // 3DC
};

// 0x4 bytes, as far as is known
struct S_0021E104_8E4
{
    u8 unk0[0x4];
};

// 0x34 bytes, as far as is known
struct S_0021E578
{
    u8 unk0[0x32];
    u16 unk32; // 32
};

// A snake that walks in the four directions and runs at the player in a straight line. Base of EnemyRope and EnemyBubbleRope. States: 0 Fall, 1 FallAnimWait, 2 Walk, 3 Wait, 4 SwitchWait, 5 RotateWait, 6 Reaction, 7 Die.
// 0xa30 bytes
class EnemyRopeBase : public EnemyRopeType
{
public:
    enum State {
        cState_Fall = 0,
        cState_FallAnimWait = 1,
        cState_Walk = 2,
        cState_Wait = 3,
        cState_SwitchWait = 4,
        cState_RotateWait = 5,
        cState_Reaction = 6,
        cState_Die = 7,
    };

    EnemyRopeBase(ActorParam* param); // 0021E578
    ~EnemyRopeBase(); // 0021ED14
    virtual void calc(); // 0021DED4 v1C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0021DD5C v60
    void enterFall(); // 0021D924
    void executeFall(); // 0021E0CC
    void enterFallAnimWait(); // 0021DD1C
    void executeFallAnimWait(); // 0021DBC8
    void enterWalk(); // 0021DA58
    void executeWalk(); // 0021E344
    void enterWait(); // 0021D9C8
    void executeWait(); // 0021E104
    void enterSwitchWait(); // 0021DCE4
    void executeSwitchWait(); // 0021DB54
    void enterRotateWait(); // 0021DC08
    void executeRotateWait(); // 0021DAA0
    void enterReaction(); // 0021DBF0
    void executeReaction(); // 0021DA68
    void enterDie(); // 0021D8F0
    void executeDie(); // 0021E0BC

    StateMachine<EnemyRopeBase> mStateMachine; // 8BC
    s8 mDirection; // 8E0
    u8 unk8E1[0x3];
    Timer mTimer; // 8E4
    BlockedDirections mBlockedDirections; // 8F0
    bool mHasHitActor; // A00
    u8 unkA01[0x3];
    RandomSelector* mDirectionSelector; // A04
    s32 mAirFrames; // A08
    s32 mStartAngle; // A0C
    s32 mTargetAngle; // A10
    EaseOutAngle* mEaseOutAngle; // A14
    sead::Vector3f mWalkVelocity; // A18
    s32 mWalkAnim; // A24
    f32 mTurnSpeed; // A28
    bool mIsRunning; // A2C
    u8 unkA2D[0x3];
};

inline EnemyRopeBase::~EnemyRopeBase()
{

}

s32 getDirection(sead::Vector3f* vector); // 0051CE74

extern sead::SafeString sEnemyRopeAnimNames[8];
extern EnemyParam sEnemyRopeParam;
