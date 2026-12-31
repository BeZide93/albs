#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyLeeverDelegate.hpp"
#include "Actor/Enemy/EnemyLeeverSandDiver.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyLeever;
struct S_0015A578;
struct S_C_006C8434_8BC;
struct S_C_006C8434_95C;
struct S_C_006C8434_968;

// 0x4 bytes, as far as is known
struct S_C_006C8434_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C8434_95C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C8434_968
{
    u8 unk0[0x4];
};

// 0x24 bytes, as far as is known
struct S_0015A578
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// Comes out of the sand near the player, chases them for a few seconds and goes back under.
// 0x9a8 bytes
class EnemyLeever : public EnemyBase
{
public:
    enum State {
        cState_Idle = 0,
        cState_Hide = 1,
        cState_Appear = 2,
        cState_Disappear = 3,
        cState_Move = 4,
        cState_SandUpStop = 5,
        cState_Reaction = 6,
        cState_Die = 7,
    };

    SEAD_RTTI_OVERRIDE(EnemyLeever, EnemyBase);
    EnemyLeever(ActorParam* param); // 0015A578
    ~EnemyLeever(); // 0015ABD0
    virtual void calc(); // 00159FB8 v1C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00159D9C v60
    void enterIdle(); // 00159A3C
    void executeIdle(); // 0015A29C
    void enterHide(); // 00159988
    void executeHide(); // 0015A244
    void enterAppear(); // 00159BF4
    void executeAppear(); // 00159DC4
    void enterDisappear(); // 00159CD8
    void executeDisappear(); // 00159BA8
    void enterMove(); // 00159A94
    void executeMove(); // 0015A2C8
    void enterSandUpStop(); // 00159D64
    void executeSandUpStop(); // 00159C7C
    void exitSandUpStop(s32 next); // 00159D54
    void enterReaction(); // 00159CD4
    void executeReaction(); // 00159B70
    void enterDie(); // 00159980
    void executeDie(); // 0015A234
    bool onCollide(ContactInfo* contact); // 004F4A50
    bool moveTo(sead::Vector3f* target); // 00159E10

    StateMachine<EnemyLeever> mStateMachine; // 8BC
    EnemyLeeverSandDiver mSandDiver; // 8E0
    u8 unk958[0x4];
    Timer mTimer; // 95C
    Timer mTargetTimer; // 968
    bool mIsOnSand; // 974
    u8 unk975[0x3];
    f32 mSpeed; // 978
    s32 mMoveAngle; // 97C
    sead::Vector3f mTargetPosition; // 980
    xlink::HandleELink mAppearEffect; // 98C
    s32 mSandPillarId; // 994
    EnemyLeeverDelegate mCollideDelegate; // 998
};
