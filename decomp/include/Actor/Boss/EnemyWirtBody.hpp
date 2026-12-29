#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/EnemyWirtBodyBossEvent.hpp"
#include "Actor/Boss/EnemyWirtBodyDelegate.hpp"
#include "Actor/Boss/EnemyWirtBodyJointCallback.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyWirtBody.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class ContactInfo;
class EnemyDamage;
class EnemyWirtBody;
class HitAttr;
struct S_00229F58;
struct S_0022A0E4;
struct S_0022A278;
struct S_0022A300;
struct S_0022A300_A70;
struct S_0022AAF0;
struct S_0022AAF0_A70;
struct S_0022AB20;
struct S_0022AB50;
struct S_0022AF70;
struct S_0022B4B8;
struct S_0022B4FC;
struct S_0022B4FC_424;
struct S_0022B628;
struct S_0022B6A4;
struct S_0022BCB8;
struct S_0022BFC8;
struct S_0022C160;
struct S_0022CA24;
struct S_0022CC08;
struct S_0022CC08_A70;
struct S_C_006D387C_8FC;
struct S_C_006D387C_A7C;
struct S_C_006D387C_C6C;
class Shadow;

// 0xd0c bytes, as far as is known
struct S_0022A0E4
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x1b4];
    s32 unk59C; // 59C
    u8 unk5A0[0x768];
    u8 unkD08; // D08
    u8 unkD09[0x3];
};

// 0xa7c bytes, as far as is known
struct S_0022A278
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x688];
    s32 unkA70; // A70
    s32 unkA74; // A74
    f32 unkA78; // A78
};

// 0x40c bytes, as far as is known
struct S_0022A300
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x3bc];
    sead::Vector3f unk3D0; // 3D0
    sead::Matrix34f unk3DC; // 3DC
};

// 0xa78 bytes, as far as is known
struct S_0022AAF0
{
    u8 unk0[0x8fc];
    S_0065E8B8_ unk8FC; // 8FC
    u8 unk920[0x150];
    S_0022AAF0_A70* unkA70; // A70
    s32 unkA74; // A74
};

// 0xa68 bytes, as far as is known
struct S_0022AB20
{
    u8 unk0[0x8fc];
    S_0065E8B8_ unk8FC; // 8FC
    u8 unk920[0x48];
    BossEvent unk968; // 968
};

// 0xd08 bytes, as far as is known
struct S_0022AB50
{
    u8 unk0[0x8];
    sead::Vector3f unk8; // 8
    u8 unk14[0x3bc];
    sead::Vector3f unk3D0; // 3D0
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x688];
    s32 unkA70; // A70
    s32 unkA74; // A74
    f32 unkA78; // A78
    u8 unkA7C[0x38];
    s32 unkAB4; // AB4
    s32 unkAB8; // AB8
    s32 unkABC; // ABC
    u8 unkAC0[0x244];
    u8 unkD04; // D04
    u8 unkD05[0x3];
};

// 0xd0c bytes, as far as is known
struct S_0022AF70
{
    u8 unk0[0x8fc];
    S_0065E8B8_ unk8FC; // 8FC
    u8 unk920[0x150];
    s32 unkA70; // A70
    s32 unkA74; // A74
    u8 unkA78[0x293];
    u8 unkD0B; // D0B
};

// 0xcc4 bytes, as far as is known
struct S_0022B4B8
{
    u8 unk0[0x570];
    s32 unk570; // 570
    s32 unk574; // 574
    s32 unk578; // 578
    u8 unk57C[0x73c];
    s32 unkCB8; // CB8
    s32 unkCBC; // CBC
    s32 unkCC0; // CC0
};

// 0xd0c bytes, as far as is known
struct S_0022B4FC
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x24];
    s32 unk40C; // 40C
    u8 unk410[0x14];
    S_0022B4FC_424* unk424; // 424
    u8 unk428[0x148];
    s32 unk570; // 570
    s32 unk574; // 574
    s32 unk578; // 578
    u8 unk57C[0x3ec];
    BossEvent unk968; // 968
    u8 unkA68[0x8];
    s32 unkA70; // A70
    s32 unkA74; // A74
    f32 unkA78; // A78
    u8 unkA7C[0x23c];
    s32 unkCB8; // CB8
    s32 unkCBC; // CBC
    s32 unkCC0; // CC0
    u8 unkCC4[0x41];
    u8 unkD05; // D05
    u8 unkD06; // D06
    u8 unkD07[0x1];
    u8 unkD08; // D08
    u8 unkD09[0x2];
    u8 unkD0B; // D0B
};

// 0xd0c bytes, as far as is known
struct S_0022B628
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x3c8];
    BossEvent unk968; // 968
    u8 unkA68[0x2a0];
    u8 unkD08; // D08
    u8 unkD09[0x3];
};

// 0xcd0 bytes, as far as is known
struct S_0022B6A4
{
    u8 unk0[0x968];
    BossEvent unk968; // 968
    u8 unkA68[0x8];
    s32 unkA70; // A70
    s32 unkA74; // A74
    f32 unkA78; // A78
    u8 unkA7C[0x254];
};

// 0xa7c bytes, as far as is known
struct S_0022BCB8
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x24];
    s32 unk40C; // 40C
    u8 unk410[0x660];
    s32 unkA70; // A70
    s32 unkA74; // A74
    f32 unkA78; // A78
};

// 0xa7c bytes, as far as is known
struct S_0022BFC8
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x688];
    s32 unkA70; // A70
    s32 unkA74; // A74
    f32 unkA78; // A78
};

// 0x920 bytes, as far as is known
struct S_0022C160
{
    u8 unk0[0x8fc];
    S_0065E8B8_ unk8FC; // 8FC
};

// 0x4 bytes, as far as is known
struct S_C_006D387C_8FC
{
    u8 unk0[0x4];
};

// 0x920 bytes, as far as is known
struct S_0022CA24
{
    u8 unk0[0x36];
    u16 unk36; // 36
    u8 unk38[0x8c4];
    S_0065E8B8_ unk8FC; // 8FC
};

// 0xd0c bytes, as far as is known
struct S_0022CC08
{
    u8 unk0[0x8fc];
    S_0065E8B8_ unk8FC; // 8FC
    u8 unk920[0x150];
    S_0022CC08_A70* unkA70; // A70
    s32 unkA74; // A74
    u8 unkA78[0x23c];
    s32 unkCB4; // CB4
    u8 unkCB8[0x50];
    u8 unkD08; // D08
    u8 unkD09[0x1];
    u8 unkD0A; // D0A
    u8 unkD0B[0x1];
};

// 0x4 bytes, as far as is known
struct S_C_006D387C_A7C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0022A300_A70
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0022AAF0_A70
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_0022B4FC_424
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_C_006D387C_C6C
{
    S_C_006D387C_C6C* unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0022CC08_A70
{
    u8 unk0[0x4];
};

// 0xcb8 bytes, as far as is known
struct S_00229F58
{
    u8 unk0[0xcb4];
    s32 unkCB4; // CB4
};

// Arrghus (Wart in Japanese), the boss of the Swamp Palace, and its counterpart in Lorule Castle (Ura): first ten shields swim around it that have to be pulled away, then it comes out of the water, jumps at the player and shoots laser beams.
// 0xd0c bytes
class EnemyWirtBody : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_AppearPre = 1,
        cState_AppearMain = 2,
        cState_AppearPost = 3,
        cState_EventStop = 4,
        cState_Wait = 5,
        cState_Round = 6,
        cState_ToSecond = 7,
        cState_AttackReady = 8,
        cState_AttackShot = 9,
        cState_AttackRecovery = 10,
        cState_AttackWait = 11,
        cState_ToJump = 12,
        cState_Tame = 13,
        cState_Jump = 14,
        cState_Ground = 15,
        cState_ToLaser = 16,
        cState_LaserReady = 17,
        cState_LaserShot = 18,
        cState_Reaction = 19,
        cState_Die = 20,
    };

    SEAD_RTTI_OVERRIDE(EnemyWirtBody, EnemyBase);
    EnemyWirtBody(ActorParam* param); // 0022CC80
    ~EnemyWirtBody(); // 0022E100
    virtual void calc(); // 0022C178 v1C
    virtual void postCalc(s32 result); // 00229FE0 v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0022C03C v5C
    void executeGround(); // 00229BE0
    void executeToJump(); // 00229DBC
    void turnToPlayer(); // 00229E24
    void enterDie(); // 0022A03C
    void executeToLaser(); // 0022A0BC
    void exitJump(s32 next); // 0022A0D8
    void enterJump(); // 0022A14C
    void enterTame(); // 0022A1D4
    void executeReaction(); // 0022A2C8
    void updateShieldPositions(bool keepsPlaces); // 0022A698
    void executeLaserShot(); // 0022ACF0
    void updateWobble(); // 0022AE40
    void executeAttackWait(); // 0022B038
    void exitGround(s32 next); // 0022B080
    void enterGround(); // 0022B0C0
    void enterToJump(); // 0022B17C
    void executeLaserReady(); // 0022B1EC
    void enterToLaser(); // 0022B464
    void enterReaction(); // 0022B4F8
    void enterLaserShot(); // 0022B768
    void enterAttackWait(); // 0022BDD8
    void enterLaserReady(); // 0022BE28
    void updateEye(); // 0022C748
    void executeDie(); // 0022C950
    void executeJump(); // 0022CA60
    void executeTame(); // 0022CB74
    bool onHit(ContactInfo* contact); // 002299CC
    void executeRound(); // 002299D0
    void enterHide(); // 0022A0E4
    void executeHide(); // 0022CA24
    void exitHide(s32 next); // 0022A0D4
    void enterAppearPre(); // 0022B6A4
    void executeAppearPre(); // 0022AAF0
    void exitAppearPre(s32 next); // 0022B624
    void enterAppearMain(); // 0022BC68
    void executeAppearMain(); // 0022AEEC
    void exitAppearMain(s32 next); // 0022BC60
    void enterAppearPost(); // 0022BCB8
    void executeAppearPost(); // 0022AF70
    void exitAppearPost(s32 next); // 0022BC64
    void enterEventStop(); // 0022B740
    void executeEventStop(); // 0022AB20
    void exitEventStop(s32 next); // 0022B628
    void enterWait(); // 0022A278
    void executeWait(); // 0022CC08
    void enterRound(); // 0022AB50
    void enterToSecond(); // 0022B4FC
    void executeToSecond(); // 0022A300
    void exitToSecond(s32 next); // 0022B4B8
    void enterAttackReady(); // 0022BFC8
    void executeAttackReady(); // 0022B428
    void enterAttackShot(); // 0022BD54
    void executeAttackShot(); // 0022AFB0
    void enterAttackRecovery(); // 0022C018
    void executeAttackRecovery(); // 0022BB78
    void startDie(); // 0022C160
    void addShield(s32 shield, s32 actorId); // 00229DEC
    void removeShield(s32 shield); // 00229F58
    void shootShield(s32 order); // 0022AA1C
    sead::Vector3f* getShieldPosition(s32 shield); // 00532554

    ActorHeap mAnimHeap; // 8BC
    s32 mShieldIds[15]; // 8C0
    StateMachine<EnemyWirtBody> mStateMachine; // 8FC
    EnemyWirtBodyDelegate mOwnHitDelegate; // 920
    EnemyWirtBodyJointCallback mJointCallback; // 930
    EnemyWirtBodyBossEvent mBossEvent; // 968
    Timer mTimer; // A70
    Timer mAttackCounter; // A7C
    Timer mLaserRoundCounter; // A88
    Timer unkA94; // A94
    HitAttr* mSecondHitAttr; // AA0
    Animator* mTransformAnimator; // AA4
    Animator* mDieAnimator; // AA8
    Animator* mWaterAnimator; // AAC
    Shadow* mRootShadow; // AB0
    s32 mTargetRoundAngle; // AB4
    s32 mRoundAngle; // AB8
    s32 mRoundSpeed; // ABC
    s32 mTurnSpeed; // AC0
    u8 unkAC4[0x4];
    s32 mShieldAngle; // AC8
    s32 mLowerRingAngle; // ACC
    s32 mMiddleRingAngle; // AD0
    s32 mUpperRingAngle; // AD4
    u8 unkAD8[0x4];
    s32 mEyeAngle; // ADC
    s32 mUpperEyelidAngle; // AE0
    s32 mLowerEyelidAngle; // AE4
    f32 mEyelidRate; // AE8
    sead::Vector3f mKnockBackVelocity; // AEC
    sead::Vector3f mTargetPosition; // AF8
    sead::Vector3f mShieldPositions[15]; // B04
    sead::Vector3f mShieldOffsets[15]; // BB8
    sead::Vector3f mLaserTarget; // C6C
    s32 mShieldSlots[15]; // C78
    s32 mShieldNum; // CB4
    sead::Vector3f mCurrentModelOffset; // CB8
    sead::Vector3f mStartAttackOffset; // CC4
    sead::Vector3f mAppearCameraTarget; // CD0
    sead::Vector3f mToSecondCameraTarget; // CDC
    sead::Vector3f mDieCameraTarget; // CE8
    f32 mLandVelocityY; // CF4
    xlink::HandleELink mLaserEffect; // CF8
    s32 mWobbleTimer; // D00
    bool mIncreasesRoundAngle; // D04
    bool mIsGravityOff; // D05
    bool mIsRaised; // D06
    u8 unkD07[0x1];
    bool mLooksAtPlayer; // D08
    bool mIsVulnerable; // D09
    bool mIsSecondHalf; // D0A
    bool mAreEyelidsTurned; // D0B
};

extern s32 cActorId_EnemyWirtShield;
extern s32 cActorId_EnemyUraWirtBody;
extern s32 cActorId_EnemyUraWirtShield;
extern s32 sLowerRingAngleOffset;
extern s32 sLowerRingAngleStep;
extern s32 sMiddleRingAngleOffset;
extern s32 sMiddleRingAngleStep;
extern s32 sUpperRingAngleOffset;
extern s32 sUpperRingAngleStep;
extern s32 sWirtTurnSpeed;
extern s32 sWirtFullTurnAngle;
extern s32 sWirtTurnSpeedSecond;
extern s32 sWirtFullTurnAngleSecond;
extern s32 sLaserRoundAcceleration;
extern s32 sLaserRoundDeceleration;
extern s32 sLaserRoundSpeedMax;
extern sead::Vector3f sWirtAppearCameraOffset;
extern sead::Vector3f sWirtHitOffset;
extern sead::Vector3f sLowerRingOffset;
extern sead::Vector3f sMiddleRingOffset;
extern sead::Vector3f sUpperRingOffset;
extern sead::Vector3f sWirtSunkenModelOffset;
extern sead::Vector3f sWirtRaisedModelOffset;
