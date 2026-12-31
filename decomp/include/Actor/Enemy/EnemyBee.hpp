#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBeeDelegate.hpp"
#include "Actor/Enemy/EnemyBeeKind.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class ContactInfo;
class EnemyBee;
class EnemyDamage;
class Event;
class HitAttr;
struct S_004CA164;
struct S_0058A168;
struct S_0058A168_430;
struct S_00725B50;
struct S_C_006EBC20_8BC;
struct S_C_006EBC20_8D8;
struct S_C_006EBC20_930;
struct S_C_006EBC20_930_4;
struct S_C_006EBC20_930_4_0;
struct S_C_006EBC20_948;
struct S_C_006EBC20_958;
struct S_C_006EBC20_980;
struct S_C_006EBC20_994;
struct S_C_006EBC20_9A0;
struct S_C_006EBC20_9C8;

// 0x3d8 bytes, as far as is known
struct S_C_006EBC20_930_4_0
{
    s32* unk0; // 0
    u8 unk4[0x2c8];
    S_C_006EBC20_930* unk2CC; // 2CC
    u8 unk2D0[0x104];
    f32 unk3D4; // 3D4
};

// 0x4 bytes, as far as is known
struct S_C_006EBC20_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006EBC20_9A0
{
    u8 unk0[0x4];
};

// 0x898 bytes, as far as is known
struct S_0058A168
{
    u8 unk0[0x430];
    S_0058A168_430* unk430; // 430
    S_0058A168_430* unk434; // 434
    u8 unk438[0x7d];
    u8 unk4B5; // 4B5
    u8 unk4B6[0x52];
    s16 unk508; // 508
    u8 unk50A[0x92];
    s32 unk59C; // 59C
    u8 unk5A0[0x2a8];
    u8 unk848; // 848
    u8 unk849[0x4d];
    u8 unk896; // 896
    u8 unk897[0x1];
};

// 0x8 bytes, as far as is known
struct S_004CA164
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006EBC20_958
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006EBC20_930_4
{
    S_C_006EBC20_930_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_006EBC20_930
{
    u8 unk0[0x4];
    S_C_006EBC20_930_4* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006EBC20_9C8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006EBC20_980
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006EBC20_948
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006EBC20_8D8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006EBC20_994
{
    u8 unk0[0x4];
};

// 0x2a bytes, as far as is known
struct S_0058A168_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// A bee. The golden one stings harder. Out of the player's bottle, or as long as the player wears the bee badge, it stings enemies instead of the player.
// 0x9d4 bytes
class EnemyBee : public EnemyBase
{
public:
    enum State {
        cState_Tree = 0,
        cState_Reaction = 1,
        cState_Die = 2,
        cState_Chase = 3,
        cState_Swarm = 4,
        cState_Escape = 5,
        cState_AttackPlayer = 6,
        cState_AttackEnemy = 7,
        cState_ChargeFirePillar = 8,
        cState_TurnFirePillar = 9,
        cState_Wander = 10,
        cState_AttackPlayerBattle = 11,
        cState_Erase = 12,
        cState_ChaseGoldBee = 13,
    };

    SEAD_RTTI_OVERRIDE(EnemyBee, EnemyBase);
    EnemyBee(ActorParam* param); // 004CC35C
    ~EnemyBee(); // 004CCFA8
    virtual void calc(); // 004CBD6C v1C
    virtual void onEventCalc(Event* event); // 004CAD84 v28
    virtual f32 getAttackRate(bool isFirst); // 00584808 v50
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 004CB9E8 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 004CB7B0 v60
    virtual bool onAttackContact(ContactInfo* contact); // 004CBFF0 v7C
    virtual bool filterOwnHit(ContactInfo* contact); // 004CC1C4 v80
    void updateFlySound(); // 004C90E8
    void startFirstState(EnemyBeeKind kind); // 004C91C8
    s32 findTargetEnemy(); // 004C9B74
    void enterTree(); // 004C9F08
    void startHelping(); // 004CA164
    void escapeIfTooMany(); // 004CA48C
    bool isOutOfReach(s32 actorId, f32 height); // 004CA6F0
    Actor* findActor(s32 actorId); // 004CADD8
    void attackNearest(); // 004CB500
    bool onCollision(ContactInfo* contact); // 004CBC0C
    void executeTree(); // 004CC2D0
    void enterReaction(); // 004CAB84
    void executeReaction(); // 004CA000
    void enterDie(); // 004C9F00
    void executeDie(); // 004CBFE0
    void enterChase(); // 004CA0DC
    void executeChase(); // 004C92BC
    void enterSwarm(); // 004CA140
    void executeSwarm(); // 004C92F0
    void enterEscape(); // 004CA298
    void executeEscape(); // 004C9794
    void enterAttackPlayer(); // 004CB360
    void executeAttackPlayer(); // 004CAAD0
    void enterAttackEnemy(); // 004CB050
    void executeAttackEnemy(); // 004CA5A4
    void enterChargeFirePillar(); // 004CB768
    void executeChargeFirePillar(); // 004CB248
    void enterTurnFirePillar(); // 004CB6E4
    void executeTurnFirePillar(); // 004CAE74
    void enterWander(); // 004CA3D0
    void executeWander(); // 004C97C0
    void enterAttackPlayerBattle(); // 004CB7E4
    void executeAttackPlayerBattle(); // 004CB598
    void enterErase(); // 004CA0F4
    void executeErase(); // 004C92EC
    void enterChaseGoldBee(); // 004CB4E8
    void executeChaseGoldBee(); // 004CAB88
    static void spawn(sead::Vector3f* position, s16 kind, s32 isGolden, s16 hasShadowLinkBadge); // 004CBB0C
    void findWanderTarget(s32 actorKind); // 004C9684
    bool turnTo(sead::Vector3f* position); // 004C9AFC
    s32 findFirePillar(); // 004CA984
    void followPlayer(); // 004CABC0
    static bool isEnemyIgnored(s32 actorId); // 004CBC30

    StateMachine<EnemyBee> mStateMachine; // 8BC
    f32 mStartHeight; // 8E0
    u8 mIsGolden; // 8E4
    EnemyBeeKind mKind; // 8E5
    u8 unk8E6[0x2];
    sead::Vector3f mTargetPosition; // 8E8
    u8 unk8F4; // 8F4
    u8 unk8F5[0x3];
    EnemyBeeDelegate mOwnCollisionDelegate; // 8F8
    bool mNeedsTwinkle; // 908
    u8 unk909[0x3];
    Timer mAttackDelayTimer; // 90C
    Timer mChargeWaitTimer; // 918
    bool mIsAttackDelayOver; // 924
    bool mIsCaught; // 925
    u8 unk926[0x2];
    s32 mTargetEnemyId; // 928
    s32 mFirePillarId; // 92C
    s32 mWanderTargetId; // 930
    s32 mStateBeforeFirePillar; // 934
    u8 unk938; // 938
    u8 mTurnStep; // 939
    u8 unk93A[0x2];
    sead::Vector3f mHoverOffset; // 93C
    Timer mHoverTimer; // 948
    s32 mStep; // 954
    Timer mCircleTimer; // 958
    f32 mCircleSpeed; // 964
    s32 mCircleAngle; // 968
    sead::Vector3f mGoalPosition; // 96C
    bool mIsCrossBattle; // 978
    u8 unk979[0x3];
    s32 mWanderActorKind; // 97C
    Timer mWanderCounter; // 980
    u8 unk98C[0x2];
    bool mHasPlayerBadge; // 98E
    bool mHasShadowLinkBadge; // 98F
    bool mIsWanderTargetInHeight; // 990
    u8 mHitCooldown; // 991
    u8 unk992[0x2];
    Timer mHitCounter; // 994
    u32 mAge; // 9A0
    HitAttr* mCurrentHitAttr; // 9A4
    EnemyBeeDelegate mAttackDelegate; // 9A8
    EnemyBeeDelegate mOwnHitFilterDelegate; // 9B8
    Timer mMoveTimer; // 9C8
};

extern s32 cActorId_EnemyTogegoma;
extern s32 cActorId_EnemyHagureHead;
extern s32 cActorId_EnemyShadowLink;
extern s32 cActorId_EnemySandBossChild;
extern s32 cActorId_EnemyBee;
extern S_00725B50* data_007278F4;
