#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyTektightDelegate.hpp"
#include "Actor/Enemy/EnemyTektightJointCallback.hpp"
#include "Actor/Enemy/TektightTarget.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyTektight;
struct S_0065E630;
struct S_C_006D36DC_8BC;
struct S_C_006D36DC_91C;
struct S_C_006D36DC_938;

// 0x4 bytes, as far as is known
struct S_C_006D36DC_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D36DC_91C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0065E630
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x3dc bytes, as far as is known
struct S_C_006D36DC_938
{
    u8 unk0[0x3d0];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
};

// A Tektite: jumps and walks at the player, or to the pillar of a Fire Rod if one is near.
// 0x93c bytes
class EnemyTektight : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Jump = 1,
        cState_Walk = 2,
        cState_Reaction = 3,
        cState_Die = 4,
    };

    SEAD_RTTI_OVERRIDE(EnemyTektight, EnemyBase);
    EnemyTektight(ActorParam* param); // 002239F8
    ~EnemyTektight(); // 00223FB8
    virtual void calc(); // 002233FC v1C
    virtual void postCalc(s32 result); // 00222C00 v20
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0022333C v60
    void enterWait(); // 00222ED8
    void executeWait(); // 002238F8
    void enterJump(); // 00222CDC
    void executeJump(); // 00223648
    void enterWalk(); // 00222F44
    void executeWalk(); // 00223970
    void enterReaction(); // 00223338
    void executeReaction(); // 0022316C
    void enterDie(); // 00222CD4
    void executeDie(); // 00223638
    void findFirePillar(); // 002231FC
    bool onCollide(ContactInfo* contact); // 00223394

    StateMachine<EnemyTektight> mStateMachine; // 8BC
    EnemyTektightJointCallback mJointCallback; // 8E0
    sead::Vector3f mTargetPosition; // 8F0
    TektightTarget mTarget; // 8FC
    u8 unk8FD[0x3];
    EnemyTektightDelegate mCollideDelegate; // 900
    sead::Vector3f mWallNormalSum; // 910
    s32 mJumpStep; // 91C
    s32 mRepeatNum; // 920
    f32 mWalkSpeed; // 924
    sead::Vector3f mMoveVelocity; // 928
    s32 mEyeAngle; // 934
    Actor* mFirePillar; // 938
};
