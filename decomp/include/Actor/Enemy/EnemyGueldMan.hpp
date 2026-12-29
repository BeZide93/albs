#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGueldManDelegate.hpp"
#include "Actor/Enemy/EnemyGueldManSandDiver.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyGueldMan;
class EnemyParam;
class HitInfo;
struct S_002138A4;
struct S_002138A4_;
struct S_00213FC0;
struct S_C_006D2B04_8BC;
struct S_C_006D2B04_95C;
struct S_C_006D2B04_968;

// 0x24 bytes, as far as is known
struct S_002138A4_
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x10];
    u16 unk20; // 20
    u8 unk22[0x2];
};

// 0x40c bytes, as far as is known
struct S_002138A4
{
    u8 unk0[0x3dc];
    sead::Matrix34f unk3DC; // 3DC
};

// 0x4 bytes, as far as is known
struct S_C_006D2B04_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2B04_95C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2B04_968
{
    u8 unk0[0x4];
};

// 0x24 bytes, as far as is known
struct S_00213FC0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// A bandit that swims under the desert sand. A sand pillar lifts it out; then it runs away and drops a rupee for every hit, ten at most.
// 0x9c4 bytes
class EnemyGueldMan : public EnemyBase
{
public:
    enum State {
        cState_Idle = 0,
        cState_Hide = 1,
        cState_Appear = 2,
        cState_Disappear = 3,
        cState_Move = 4,
        cState_SandUpStop = 5,
        cState_Fall = 6,
        cState_RunAway = 7,
        cState_Reaction = 8,
        cState_Die = 9,
    };

    SEAD_RTTI_OVERRIDE(EnemyGueldMan, EnemyBase);
    EnemyGueldMan(ActorParam* param); // 00213FC0
    ~EnemyGueldMan(); // 00214734
    virtual bool preCalc(); // 00212ADC v18
    virtual void calc(); // 00213A0C v1C
    virtual f32 getDamageRate(HitInfo* hit); // 002133E8 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002137C0 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00213798 v60
    void enterIdle(); // 00213048
    void executeIdle(); // 00213DF8
    void enterHide(); // 00212F68
    void executeHide(); // 00213D94
    void enterAppear(); // 00213404
    void executeAppear(); // 00212B5C
    void enterDisappear(); // 00213658
    void executeDisappear(); // 002132AC
    void enterMove(); // 002130A0
    void executeMove(); // 00213E24
    void enterSandUpStop(); // 00213724
    void executeSandUpStop(); // 00213550
    void exitSandUpStop(s32 next); // 00213714
    void enterFall(); // 00212F18
    void executeFall(); // 00213CF0
    void enterRunAway(); // 00213554
    void executeRunAway(); // 00212C80
    void enterReaction(); // 002135D0
    void executeReaction(); // 00213130
    void enterDie(); // 00212C78
    void executeDie(); // 00213CE0
    void setModelVisible(bool isInSand); // 0021319C
    bool onCollide(ContactInfo* contact); // 002138A4

    StateMachine<EnemyGueldMan> mStateMachine; // 8BC
    EnemyGueldManSandDiver mSandDiver; // 8E0
    u8 unk958[0x4];
    Timer mTimer; // 95C
    Timer mBlockedTimer; // 968
    f32 mSpeed; // 974
    s32 mMoveAngle; // 978
    sead::Vector3f unk97C; // 97C
    sead::Vector3f mLastPosition; // 988
    sead::Vector3f mNormalBodyOffset; // 994
    xlink::HandleELink mAppearEffect; // 9A0
    s32 unk9A8; // 9A8
    EnemyGueldManDelegate mCollideDelegate; // 9AC
    s32 mRupeeNum; // 9BC
    bool mHasTouchedWall; // 9C0
    bool mReturnsToLastPosition; // 9C1
    u8 unk9C2[0x2];
};

extern s32 sEnemyGueldManFallTurnMax;
extern sead::SafeString sEnemyGueldManMaterialAnimNames[1];
extern sead::SafeString sEnemyGueldManAnimNames[8];
extern sead::Vector3f sEnemyGueldManExtraOffset;
extern EnemyParam sEnemyGueldManParam;
