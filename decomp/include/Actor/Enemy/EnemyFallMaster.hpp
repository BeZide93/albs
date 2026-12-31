#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyFallMasterDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class EnemyFallMaster;
class HitAttr;
struct S_C_006DB088_8BC;
struct S_C_006DB088_91C;
struct S_C_006DB088_928;
struct S_C_006DB088_938;
class Shadow;

// 0x4 bytes, as far as is known
struct S_C_006DB088_938
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DB088_91C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DB088_928
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DB088_8BC
{
    u8 unk0[0x4];
};

// A big hand that hides above the player, drops down on them and, if it gets them, carries them back to the entrance.
// 0x98c bytes
class EnemyFallMaster : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_Wait = 2,
        cState_AirWait = 3,
        cState_Reaction = 4,
        cState_Fall = 5,
        cState_LookAround = 6,
        cState_Disappear = 7,
        cState_Attack = 8,
        cState_AttackEnd = 9,
        cState_Die = 10,
    };

    SEAD_RTTI_OVERRIDE(EnemyFallMaster, EnemyBase);
    EnemyFallMaster(ActorParam* param); // 002A19B0
    ~EnemyFallMaster(); // 002A22B4
    virtual void calc(); // 002A13A0 v1C
    virtual void postCalc(s32 result); // 002A06C4 v20
    virtual bool isInRange(); // 002A11CC v34
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002A1270 v5C
    virtual bool kill(s32 dropsItem, u8 deathKind); // 002A17C0 v78
    void carryPlayer(); // 002A10C0
    void enterHide(); // 002A07AC
    void executeHide(); // 002A18C8
    void enterAppear(); // 002A0BE8
    void executeAppear(); // 0029FBDC
    void enterWait(); // 002A08F8
    void executeWait(); // 002A1934
    void enterAirWait(); // 002A0F2C
    void executeAirWait(); // 002A0714
    void enterReaction(); // 002A0FA4
    void executeReaction(); // 002A0970
    void enterFall(); // 002A07A8
    void executeFall(); // 002A18C4
    void enterLookAround(); // 002A107C
    void executeLookAround(); // 002A0EE0
    void enterDisappear(); // 002A0FE8
    void executeDisappear(); // 002A0AA4
    void enterAttack(); // 002A0DF4
    void executeAttack(); // 002A04B4
    void exitAttack(s32 next); // 002A0BD4
    void enterAttackEnd(); // 002A0FD0
    void executeAttackEnd(); // 002A0A44
    void enterDie(); // 002A0790
    void executeDie(); // 002A1754
    void startLandAttack(); // 002A11DC
    bool onMoveContact(ContactInfo* contact); // 002A12C0
    bool onLandAttackContact(ContactInfo* contact); // 002A1864

    Timer mLandAttackTimer; // 8BC
    sead::Vector3f mLandAttackOffset; // 8C8
    Collider* mLandAttack; // 8D4
    CollisionShape* mLandAttackShape; // 8D8
    HitAttr* mLandAttackHitAttr; // 8DC
    EnemyFallMasterDelegate mLandAttackDelegate; // 8E0
    u8 unk8F0[0x4];
    f32 mBaseHeight; // 8F4
    f32 mFollowRate; // 8F8
    f32 mFollowMaxStep; // 8FC
    f32 mGravity; // 900
    f32 mGroundHeight; // 904
    u8 unk908[0x2];
    u16 mStep; // 90A
    s32 mCenterJoint; // 90C
    Timer mStateTimer; // 910
    Timer mFadeInTimer; // 91C
    Timer mChaseTimer; // 928
    s32 mTargetAngle; // 934
    StateMachine<EnemyFallMaster> mStateMachine; // 938
    Shadow* mFallShadow; // 95C
    sead::Vector3f mFollowPosition; // 960
    sead::Vector3f mPlayerOffset; // 96C
    EnemyFallMasterDelegate mMoveContactDelegate; // 978
    bool mLeavesAfterReaction; // 988
    bool mHasGroundHeight; // 989
    u8 unk98A[0x2];
};
