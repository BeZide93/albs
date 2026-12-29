#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Enemy/EnemyIronSoldierChainLink.hpp"
#include "Actor/Enemy/EnemyIronSoldierDelegate.hpp"
#include "Actor/Enemy/EnemyIronSoldierJointCallback.hpp"
#include "Actor/Enemy/EnemyIronSoldierType.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "Scene/TitleTriforce.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineTaskFileFormatCheck.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ActorProfile;
class Collider;
class CollisionShape;
class ContactInfo;
class EnemyBase;
class EnemyDamage;
class EnemyIronSoldierBase;
class EnemyParam;
class EnemyReaction;
class HitAttr;
class HitInfo;
struct S_0037EB40;
struct S_0037EC94;
struct S_0037EEE8;
struct S_0037EEE8_0;
struct S_0037F0A8;
struct S_0037F1C0;
struct S_0037F268;
struct S_0037F268_A20;
struct S_0037F268_A24;
struct S_0037F268_A28;
struct S_0037F268_A2C;
struct S_0037F268_A70;
struct S_0037F7E8;
struct S_0037F880;
struct S_0037FA3C;
struct S_0037FA3C_510;
struct S_0037FAE0;
struct S_0037FAE0_;
struct S_0038035C;
struct S_00380544;
struct S_00380600;
struct S_0038128C;
struct S_003813A4;
struct S_003813A4_430;
struct S_003813E8;
struct S_003818A4;
struct S_00381C30;
struct S_00381C44;
struct S_00542A94;
struct S_C_006E5F84_A1C;
struct S_C_006E5F84_A48;
struct S_C_006E5F84_A70;
struct S_C_006E5F84_AF4;
namespace sead { class Heap; }

// 0xa9c bytes, as far as is known
struct S_0037EB40
{
    u8 unk0[0x54];
    u16 unk54; // 54
    u8 unk56[0x276];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x104];
    f32 unk3D4; // 3D4
    u8 unk3D8[0x10];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x6a4];
    sead::Vector3f unkA90; // A90
};

// 0xb30 bytes, as far as is known
struct S_0037F0A8
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x4ac];
    u8 unkA4C; // A4C
    u8 unkA4D[0xd7];
    u8 unkB24; // B24
    u8 unkB25[0x8];
    u8 unkB2D; // B2D
    u8 unkB2E[0x2];
};

// 0xb44 bytes, as far as is known
struct S_0037F1C0
{
    u8 unk0[0xb2c];
    u8 unkB2C; // B2C
    u8 unkB2D[0xf];
    xlink::HandleELink unkB3C; // B3C
};

// 0x514 bytes, as far as is known
struct S_0037F268
{
    u8 unk0[0x54];
    s16 unk54; // 54
    u8 unk56[0x276];
    sead::Heap* unk2CC; // 2CC
    ActorProfile* unk2D0; // 2D0
    u8 unk2D4[0xfc];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    u8 unk3DC[0x68];
    s32 unk444; // 444
    u8 unk448[0x9c];
    sead::Matrix34f unk4E4; // 4E4
};

// 0x10 bytes, as far as is known
struct S_0037F268_A28
{
    s32 unk0; // 0
    S_0037F268* unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0037F268_A2C
{
    s32 unk0; // 0
    S_0037F268* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0xb30 bytes, as far as is known
struct S_0037F7E8
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    s32 unk3E8; // 3E8
    u8 unk3EC[0x6ec];
    s32 unkAD8; // AD8
    u8 unkADC[0x50];
    u8 unkB2C; // B2C
    u8 unkB2D[0x3];
};

// 0xb30 bytes, as far as is known
struct S_0037F880
{
    u8 unk0[0xad8];
    s32 unkAD8; // AD8
    u8 unkADC[0xc];
    s32 unkAE8; // AE8
    s32 unkAEC; // AEC
    f32 unkAF0; // AF0
    s32 unkAF4; // AF4
    s32 unkAF8; // AF8
    f32 unkAFC; // AFC
    u8 unkB00[0xc];
    f32 unkB0C; // B0C
    u8 unkB10[0x1c];
    u8 unkB2C; // B2C
    u8 unkB2D; // B2D
    u8 unkB2E; // B2E
    u8 unkB2F; // B2F
};

// 0xb44 bytes, as far as is known
struct S_0037EEE8
{
    S_0037EEE8_0* unk0; // 0
    u8 unk4[0x2a];
    u16 unk2E; // 2E
    u8 unk30[0x2f0];
    TitleTriforce unk320; // 320
    u8 unk4B8[0x5d8];
    sead::Vector3f unkA90; // A90
    u8 unkA9C[0x4c];
    s32 unkAE8; // AE8
    s32 unkAEC; // AEC
    f32 unkAF0; // AF0
    u8 unkAF4[0xc];
    u8 unkB00; // B00
    u8 unkB01[0xb];
    f32 unkB0C; // B0C
    u8 unkB10[0x16];
    u16 unkB26; // B26
    u8 unkB28[0x2];
    u16 unkB2A; // B2A
    u8 unkB2C; // B2C
    u8 unkB2D; // B2D
    u8 unkB2E; // B2E
    u8 unkB2F; // B2F
    u8 unkB30[0x3];
    u8 unkB33; // B33
    u8 unkB34[0x8];
    xlink::HandleELink unkB3C; // B3C
};

// 0xafc bytes, as far as is known
struct S_0037FA3C
{
    u8 unk0[0x508];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_0037FA3C_510* unk510; // 510
    u8 unk514[0x534];
    S_006678C0 unkA48; // A48
    u8 unkA6C[0x88];
    s32 unkAF4; // AF4
    s32 unkAF8; // AF8
};

// 0x5 bytes, as far as is known
struct S_0037FA3C_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0037FAE0
{
    u8 unk0[0x4];
};

// 0xb04 bytes, as far as is known
struct S_0037FAE0_
{
    u8 unk0[0xa18];
    S_0037FAE0 unkA18; // A18
    u8 unkA1C[0xc0];
    S_0037FAE0* unkADC; // ADC
    s32 unkAE0; // AE0
    f32 unkAE4; // AE4
    S_0037FAE0* unkAE8; // AE8
    s32 unkAEC; // AEC
    u8 unkAF0[0x10];
    u8 unkB00; // B00
    u8 unkB01[0x3];
};

// 0xb0 bytes, as far as is known
struct S_C_006E5F84_A70
{
    u8 unk0[0x74];
    sead::Vector3f unk74; // 74
    sead::Matrix34f unk80; // 80
};

// 0x30 bytes, as far as is known
struct S_C_006E5F84_A1C
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
};

// 0xb30 bytes, as far as is known
struct S_0038035C
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x1b0];
    s32 unk59C; // 59C
    u8 unk5A0[0x478];
    s32 unkA18; // A18
    u8 unkA1C[0xf8];
    f32 unkB14; // B14
    u8 unkB18[0x14];
    u8 unkB2C; // B2C
    u8 unkB2D; // B2D
    u8 unkB2E[0x1];
    u8 unkB2F; // B2F
};

// 0xadc bytes, as far as is known
struct S_00380544
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x6fc];
    s32 unkAD8; // AD8
};

// 0xb2c bytes, as far as is known
struct S_00380600
{
    u8 unk0[0xa48];
    S_006678C0 unkA48; // A48
    u8 unkA6C[0xbe];
    u16 unkB2A; // B2A
};

// 0xb30 bytes, as far as is known
struct S_0038128C
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x58c];
    u8 unkB2C; // B2C
    u8 unkB2D; // B2D
    u8 unkB2E[0x1];
    u8 unkB2F; // B2F
};

// 0xb44 bytes, as far as is known
struct S_0037EC94
{
    u8 unk0[0x2e];
    u16 unk2E; // 2E
    u8 unk30[0x2f4];
    EventPlayer unk324; // 324
    u8 unk364[0x78];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x1ac];
    s32 unk59C; // 59C
    u8 unk5A0[0x4a8];
    S_006678C0 unkA48; // A48
    u8 unkA6C[0x24];
    sead::Vector3f unkA90; // A90
    u8 unkA9C[0x20];
    f32 unkABC; // ABC
    f32 unkAC0; // AC0
    f32 unkAC4; // AC4
    u8 unkAC8[0x10];
    s32 unkAD8; // AD8
    u8 unkADC[0xc];
    s32 unkAE8; // AE8
    s32 unkAEC; // AEC
    f32 unkAF0; // AF0
    s32 unkAF4; // AF4
    s32 unkAF8; // AF8
    f32 unkAFC; // AFC
    u8 unkB00[0x4];
    f32 unkB04; // B04
    u8 unkB08[0x1c];
    u8 unkB24; // B24
    u8 unkB25[0x3];
    u16 unkB28; // B28
    u16 unkB2A; // B2A
    u8 unkB2C; // B2C
    u8 unkB2D[0x5];
    u8 unkB32; // B32
    u8 unkB33; // B33
    u8 unkB34[0x8];
    xlink::HandleELink unkB3C; // B3C
};

// 0xafc bytes, as far as is known
struct S_003813A4
{
    u8 unk0[0x430];
    S_003813A4_430* unk430; // 430
    u8 unk434[0xd4];
    s16 unk508; // 508
    u8 unk50A[0x5ea];
    s32 unkAF4; // AF4
    s32 unkAF8; // AF8
};

// 0xb30 bytes, as far as is known
struct S_003813E8
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x700];
    s32 unkAE8; // AE8
    s32 unkAEC; // AEC
    f32 unkAF0; // AF0
    u8 unkAF4[0x18];
    f32 unkB0C; // B0C
    u8 unkB10[0x1c];
    u8 unkB2C; // B2C
    u8 unkB2D; // B2D
    u8 unkB2E; // B2E
    u8 unkB2F; // B2F
};

// 0x4c bytes, as far as is known
struct S_0037EEE8_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0xb08 bytes, as far as is known
struct S_003818A4
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x4];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4];
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x628];
    S_0013C688 unkA18; // A18
    u8 unkA20[0xb8];
    s32 unkAD8; // AD8
    u8 unkADC[0x28];
    f32 unkB04; // B04
};

// 0x4 bytes, as far as is known
struct S_C_006E5F84_A48
{
    u8 unk0[0x4];
};

// 0x5a0 bytes, as far as is known
struct S_00381C30
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0xadc bytes, as far as is known
struct S_00381C44
{
    u8 unk0[0xa18];
    S_0013C688 unkA18; // A18
    u8 unkA20[0x28];
    S_006678C0 unkA48; // A48
    u8 unkA6C[0x6c];
    s32 unkAD8; // AD8
};

// 0x514 bytes, as far as is known
struct S_00542A94
{
    u8 unk0[0x510];
    EnemyReaction* unk510; // 510
};

// 0x168 bytes, as far as is known
struct S_0037F268_A70
{
    u8 unk0[0x74];
    s32 unk74; // 74
    s32 unk78; // 78
    s32 unk7C; // 7C
    u8 unk80[0xe4];
    s32 unk164; // 164
};

// 0x10 bytes, as far as is known
struct S_0037F268_A24
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x30 bytes, as far as is known
struct S_0037F268_A20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x1c];
    s32 unk2C; // 2C
};

// 0x2a bytes, as far as is known
struct S_003813A4_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_006E5F84_AF4
{
    u8 unk0[0x4];
};

// The soldiers with a ball and chain (normal, silver and with fire): they swing the ball around them, throw it and pull it back.
// 0xb5c bytes
class EnemyIronSoldierBase : public EnemyIronSoldierType
{
public:
    enum State {
        cState_OpDemoWait = 0,
        cState_OpDemo = 1,
        cState_Wait = 2,
        cState_Move = 3,
        cState_Find = 4,
        cState_MenaceWait = 5,
        cState_FightMove = 6,
        cState_FightAttack = 7,
        cState_Guard = 8,
        cState_Reaction = 9,
        cState_Die = 10,
    };

    EnemyIronSoldierBase(ActorParam* param); // 00381E94
    ~EnemyIronSoldierBase(); // 003829A4
    virtual void calc(); // 003819D4 v1C
    virtual void postCalc(s32 result); // 0037F0EC v20
    virtual f32 getDamageRate(HitInfo* hit); // 003803F4 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00381820 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 003815C0 v60
    virtual void onFocusStart(); // 0038169C v6C
    virtual void onFocusEnd(); // 00381690 v70
    virtual EnemyBase* onFocusPrepare(); // 00381588 v74
    void updateBall(); // 0037FC58
    void updateChain(); // 00380B64
    bool isBallBlocked(); // 0037EB40
    void executeGuard(); // 0037EC6C
    void startSwingFire(); // 0037EC94
    void executeOpDemo(); // 0037EE4C
    void startIdleFire(); // 0037EEE8
    bool onBallContact(ContactInfo* contact); // 0037F0A8
    void enterDie(); // 0037F1C0
    void createBall(); // 0037F268
    bool onBallHit(ContactInfo* contact); // 0037F7E4
    void enterFind(); // 0037F7E8
    void enterMove(); // 0037F880
    void enterWait(); // 0037F988
    void executeReaction(); // 0037FA3C
    void updateLookAround(); // 0037FAE0
    void executeFightMove(); // 003801C8
    void enterGuard(); // 0038035C
    void enterOpDemo(); // 00380544
    void executeMenaceWait(); // 003805A4
    void executeOpDemoWait(); // 00380600
    bool noticesPlayer(); // 0038063C
    void executeFightAttack(); // 003807B0
    void enterReaction(); // 0038128C
    void enterFightMove(); // 003812BC
    bool filterBodyHit(ContactInfo* contact); // 003813A4
    void enterMenaceWait(); // 003813E8
    void enterOpDemoWait(); // 0038148C
    void enterFightAttack(); // 00381528
    void approachPlayer(); // 003818A4
    void executeDie(); // 00381C30
    bool onMoveContact(ContactInfo* contact); // 00381C40
    void executeFind(); // 00381C44
    void executeMove(); // 00381C98
    void executeWait(); // 00381E34

    ActorHeap mAnimHeap; // 8BC
    ActorHeap mBallHeap; // 8C0
    ActorHeap mChainHeap; // 8C4
    EnemyIronSoldierChainLink mChain[10]; // 8C8
    EnemyIronSoldierJointCallback mJointCallback; // A08
    Collider* mBallCollider; // A1C
    CollisionShape* mBallShape; // A20
    CollisionShape* mBallShape2; // A24
    EnemyIronSoldierDelegate* mBallContactDelegate; // A28
    EnemyIronSoldierDelegate* mBallHitDelegate; // A2C
    u8 unkA30[0x18];
    StateMachine<EnemyIronSoldierBase> mStateMachine; // A48
    ActorModel* mHandleModel; // A6C
    ActorModel* mBallModel; // A70
    u8 unkA74[0x4];
    sead::Vector3f mLeftArmPosition; // A78
    sead::Vector3f mHandlePosition; // A84
    sead::Vector3f mBallPosition; // A90
    EnemyIronSoldierDelegate mMoveContactDelegate; // A9C
    EnemyIronSoldierDelegate mBodyFilterDelegate; // AAC
    sead::Vector3f mBallVelocity; // ABC
    s32 mSwingAngle; // AC8
    s32 mSwingSpeed; // ACC
    s32 mBallAngle; // AD0
    s32 mBallRoll; // AD4
    s32 mTargetAngle; // AD8
    Timer mLookTimer; // ADC
    Timer mStateTimer; // AE8
    Timer mHitCounter; // AF4
    u8 mLookPhase; // B00
    u8 unkB01[0x3];
    f32 mWalkSpeed; // B04
    f32 mChainLength; // B08
    f32 mChainLengthRate; // B0C
    f32 mBallDistance; // B10
    f32 mBallScale; // B14
    f32 mSwingRate; // B18
    s32 mLeftHandJoint; // B1C
    s32 mChainJoint; // B20
    u8 mAttackStep; // B24
    u8 unkB25[0x1];
    u16 mSwingFireEndFrames; // B26
    u16 mIdleFireEndFrames; // B28
    u16 mDemoFrames; // B2A
    bool mIsSwinging; // B2C
    bool mIsBallThrown; // B2D
    bool mHasNoticedPlayer; // B2E
    bool mIsReturning; // B2F
    bool mIsBallPlaced; // B30
    bool mHasMaterialAnim; // B31
    bool mWasFocused; // B32
    bool mIsInDemo; // B33
    bool mIsVulnerable; // B34
    u8 unkB35[0x3];
    HitAttr* mBallHitAttr; // B38
    xlink::HandleELink mBallFire; // B3C
    xlink::HandleELink mBallFireLight; // B44
    xlink::HandleELink mBallIdleFire; // B4C
    xlink::HandleELink mBallIdleFireLight; // B54
};

inline EnemyIronSoldierBase::~EnemyIronSoldierBase()
{

}

extern s32 cActorId_EnemyIronSoldierSilver;
extern s32 cActorId_EnemyIronSoldierFire;
extern s32 sIronSoldierSightAngle;
extern s32 sIronSoldierSwingHitAngle;
extern sead::SafeString sEnemyIronSoldierModelNames[4];
extern sead::SafeString sEnemyIronSoldierGreatModelNames[4];
extern EnemyParam sEnemyIronSoldierParam;
extern EnemyParam sEnemyIronSoldierGreatParam;
