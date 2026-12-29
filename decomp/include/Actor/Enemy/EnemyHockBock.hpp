#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyHockBockDelegate.hpp"
#include "Actor/Enemy/EnemyHockBockSandDiver.hpp"
#include "Actor/Enemy/EnemyLeeverSandDiver.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ActorProfile;
class Animator;
class ContactInfo;
class EnemyDamage;
class EnemyHockBock;
class EnemyHockBockBody;
class EnemyParam;
class HitInfo;
class Rail;
struct S_00214750;
struct S_00214750_;
struct S_00214990;
struct S_002149BC;
struct S_002149BC_AB8;
struct S_00214A40;
struct S_00214C50;
struct S_00215254;
struct S_0021529C;
struct S_0021529C_40C;
struct S_0021529C_968;
struct S_00215694;
struct S_002156B4;
struct S_002156B4_A50;
struct S_002156B4_A50_28;
struct S_002156B4_A50_28_0;
struct S_002156B4_A58;
struct S_00215814;
struct S_0021582C;
struct S_00215874;
struct S_00215AB8;
struct S_00215E7C;
struct S_002169CC;
struct S_00216BB4;
struct S_00216C60;
struct S_00216CDC;
struct S_004FC8D8_0;
struct S_004FC994_0;
struct S_004FC994_0_20;
struct S_004FC994__20;
struct S_C_006D2BEC_8BC;
struct S_C_006D2BEC_95C;
struct S_C_006D2BEC_95C_18;
struct S_C_006D2BEC_95C_1C;
struct S_C_006D2BEC_95C_1C_14;
struct S_C_006D2BEC_964;
struct S_C_006D2BEC_A50;
struct S_C_006D2BEC_A50_28;
struct S_C_006D2BEC_A50_28_0;
struct S_C_006D2BEC_A58;
struct S_C_006D2BEC_A90;
struct S_C_006D2BEC_AA0;
struct S_C_006D2BEC_AD0;
struct S_C_006D2BEC_ADC;
struct S_C_006D2BEC_AE8;
struct S_C_006D2BEC_AF4;
class Shadow;

// 0x1c bytes, as far as is known
struct S_00214750_
{
    u8 unk0[0x10];
    sead::Vector3f unk10; // 10
};

// 0xa38 bytes, as far as is known
struct S_00214750
{
    u8 unk0[0xa20];
    sead::Vector3f unkA20; // A20
    sead::Vector3f unkA2C; // A2C
};

// 0x5a0 bytes, as far as is known
struct S_00214990
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x1b4];
    s32 unk59C; // 59C
};

// 0xac0 bytes, as far as is known
struct S_002149BC
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x4cc];
    StateMachine<EnemyHockBock> unk8BC; // 8BC
    u8 unk8E0[0x1d8];
    S_002149BC_AB8* unkAB8; // AB8
    s32 unkABC; // ABC
};

// 0xadc bytes, as far as is known
struct S_00214A40
{
    u8 unk0[0xad0];
    s32 unkAD0; // AD0
    s32 unkAD4; // AD4
    f32 unkAD8; // AD8
};

// 0x8e0 bytes, as far as is known
struct S_00214C50
{
    u8 unk0[0x8bc];
    StateMachine<EnemyHockBock> unk8BC; // 8BC
};

// 0x28 bytes, as far as is known
struct S_C_006D2BEC_95C
{
    sead::Vector3f unk0; // 0
    u8 unkC[0xc];
    S_C_006D2BEC_95C_18* unk18; // 18
    S_C_006D2BEC_95C_1C* unk1C; // 1C
    u8 unk20[0x8];
};

// 0x418 bytes, as far as is known
struct S_00215254
{
    u8 unk0[0x3e8];
    sead::Matrix34f unk3E8; // 3E8
};

// 0x96c bytes, as far as is known
struct S_0021529C
{
    u8 unk0[0x2d0];
    ActorProfile* unk2D0; // 2D0
    u8 unk2D4[0x138];
    S_0021529C_40C* unk40C; // 40C
    u8 unk410[0x198];
    EnemyParts unk5A8; // 5A8
    u8 unk654[0x308];
    s32 unk95C; // 95C
    s32 unk960; // 960
    s32 unk964; // 964
    S_0021529C_968* unk968; // 968
};

// 0xa4 bytes, as far as is known
struct S_0021529C_40C
{
    u8 unk0[0x74];
    sead::Matrix34f unk74; // 74
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_8BC
{
    u8 unk0[0x4];
};

// 0x8e0 bytes, as far as is known
struct S_00215694
{
    u8 unk0[0x8bc];
    StateMachine<EnemyHockBock> unk8BC; // 8BC
};

// 0xa60 bytes, as far as is known
struct S_002156B4
{
    u8 unk0[0x368];
    f32 unk368; // 368
    f32 unk36C; // 36C
    f32 unk370; // 370
    u8 unk374[0x5c];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    S_0013C688 unk3E8; // 3E8
    u8 unk3F0[0x4cc];
    StateMachine<EnemyHockBock> unk8BC; // 8BC
    u8 unk8E0[0x158];
    f32 unkA38; // A38
    f32 unkA3C; // A3C
    f32 unkA40; // A40
    u8 unkA44[0xc];
    S_002156B4_A50* unkA50; // A50
    s32 unkA54; // A54
    S_002156B4_A58* unkA58; // A58
    s32 unkA5C; // A5C
};

// 0x5a0 bytes, as far as is known
struct S_00215814
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0xb3c bytes, as far as is known
struct S_0021582C
{
    u8 unk0[0x8bc];
    StateMachine<EnemyHockBock> unk8BC; // 8BC
    u8 unk8E0[0x2c];
    s32 unk90C; // 90C
    u8 unk910[0x22b];
    u8 unkB3B; // B3B
};

// 0xac4 bytes, as far as is known
struct S_00215874
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x340];
    EnemyLeeverSandDiver unk8E0; // 8E0
    u8 unk958[0x100];
    s32 unkA58; // A58
    s32 unkA5C; // A5C
    u8 unkA60[0x58];
    s32 unkAB8; // AB8
    s32 unkABC; // ABC
    f32 unkAC0; // AC0
};

// 0x5a0 bytes, as far as is known
struct S_00215AB8
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0x958 bytes, as far as is known
struct S_00215E7C
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0x340];
    EnemyLeeverSandDiver unk8E0; // 8E0
};

// 0x18 bytes, as far as is known
struct S_C_006D2BEC_95C_1C
{
    u8 unk0[0x14];
    S_C_006D2BEC_95C_1C_14* unk14; // 14
};

// 0xc bytes, as far as is known
struct S_C_006D2BEC_95C_1C_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
};

// 0x28 bytes, as far as is known
class EnemyHockBockBody
{
public:
    EnemyHockBockBody(); // 002164B0

    sead::Vector3f mPosition; // 0
    sead::Vector3f mOffset; // C
    ActorModel* mModel; // 18
    Animator* mAnim; // 1C
    Shadow* mShadow; // 20
    s32 mAngle; // 24
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_A90
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_AF4
{
    u8 unk0[0x4];
};

// 0xb4c bytes, as far as is known
struct S_002169CC
{
    u8 unk0[0x8c0];
    u8 unk8C0; // 8C0
    u8 unk8C1[0x13b];
    sead::Vector3f unk9FC; // 9FC
    u8 unkA08[0x5c];
    s32 unkA64; // A64
    u8 unkA68[0x38];
    s32 unkAA0; // AA0
    s32 unkAA4; // AA4
    f32 unkAA8; // AA8
    u8 unkAAC[0x8c];
    u8 unkB38; // B38
    u8 unkB39[0x3];
    u8 unkB3C; // B3C
    u8 unkB3D[0x3];
    f32 unkB40; // B40
    u8 unkB44[0x4];
    f32 unkB48; // B48
};

// 0xae4 bytes, as far as is known
struct S_00216BB4
{
    u8 unk0[0xadc];
    s32 unkADC; // ADC
    s32 unkAE0; // AE0
};

// 0x418 bytes, as far as is known
struct S_00216C60
{
    u8 unk0[0x3d4];
    f32 unk3D4; // 3D4
    u8 unk3D8[0x10];
    sead::Matrix34f unk3E8; // 3E8
};

// 0x8 bytes, as far as is known
struct S_004FC994_0_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_004FC994__20
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002149BC_AB8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0021529C_968
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_A58
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_C_006D2BEC_A50
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_C_006D2BEC_A50_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_A50_28
{
    S_C_006D2BEC_A50_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_C_006D2BEC_A50_28_0
{
    u8 unk0[0x18];
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_002156B4_A58
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_002156B4_A50
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    S_002156B4_A50_28* unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_002156B4_A50_28
{
    S_002156B4_A50_28_0* unk0; // 0
};

// 0x24 bytes, as far as is known
struct S_002156B4_A50_28_0
{
    u8 unk0[0x18];
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x100 bytes, as far as is known
struct S_C_006D2BEC_95C_18
{
    u8 unk0[0xe4];
    s32 unkE4; // E4
    u8 unkE8[0x8];
    s32 unkF0; // F0
    u8 unkF4[0x8];
    s32 unkFC; // FC
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_964
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_ADC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_AE8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_AA0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2BEC_AD0
{
    u8 unk0[0x4];
};

// 0x168 bytes, as far as is known
struct S_004FC8D8_0
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

// 0x138 bytes, as far as is known
struct S_004FC994_0
{
    u8 unk0[0x20];
    S_004FC994_0_20* unk20; // 20
    u8 unk24[0x110];
    f32 unk134; // 134
};

// 0x2a0 bytes, as far as is known
struct S_00216CDC
{
    u8 unk0[0x29c];
    s32 unk29C; // 29C
};

// A head on a stack of up to three bodies that hops through the desert. It can only be hurt once its bodies are knocked away; each flies off as an EnemyHockBockBullet. States: 0 Standby, 1 InGround, 2 EscapeAttack, 3 InSandPillar, 4 Separate, 5 Fall, 6 TouchDown, 7 RefrectWall, 8 Jump, 9 Fly, 10 DiveGround, 11 Reaction, 12 Die.
// 0xb50 bytes
class EnemyHockBock : public EnemyBase
{
public:
    enum State {
        cState_Standby = 0,
        cState_InGround = 1,
        cState_EscapeAttack = 2,
        cState_InSandPillar = 3,
        cState_Separate = 4,
        cState_Fall = 5,
        cState_TouchDown = 6,
        cState_RefrectWall = 7,
        cState_Jump = 8,
        cState_Fly = 9,
        cState_DiveGround = 10,
        cState_Reaction = 11,
        cState_Die = 12,
    };

    SEAD_RTTI_OVERRIDE(EnemyHockBock, EnemyBase);
    EnemyHockBock(ActorParam* param); // 00216CDC
    ~EnemyHockBock(); // 00217948
    virtual bool preCalc(); // 0021474C v18
    virtual void calc(); // 002164E4 v1C
    virtual void postCalc(s32 result); // 002147E0 v20
    virtual bool isInRange(); // 00215E64 v34
    virtual f32 getDamageRate(HitInfo* hit); // 0021551C v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00216218 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00216208 v60
    void exitFly(s32 next); // 00214874
    void enterDie(); // 0021488C
    void enterFly(); // 002148C8
    void executeReaction(); // 00214B48
    void updateStack(); // 00214C68
    void executeDiveGround(); // 00215538
    void enterReaction(); // 002158D4
    void playJumpAnim(f32 frame); // 00215B90
    void playLiftAnim(); // 00215CF4
    void exitDiveGround(s32 next); // 00215E24
    void enterDiveGround(); // 00215E38
    void updateBodyModels(); // 00215EC4
    bool isSquashed(); // 00215F70
    void updateBodyAnims(); // 00216020
    bool isNearGround(); // 002160F0
    void executeDie(); // 002166C8
    void executeFly(); // 002166DC
    bool onHit(ContactInfo* contact); // 004F7E20
    bool onCollide(ContactInfo* contact); // 002169CC
    bool filterPush(ContactInfo* contact); // 00216BB4
    bool onGroundContact(ContactInfo* contact); // 00214750
    void enterStandby(); // 003C2698
    void executeStandby(); // 00214964
    void exitStandby(s32 next); // 003C2668
    void enterInGround(); // 00215874
    void executeInGround(); // 002149BC
    void exitInGround(s32 next); // 00215810
    void enterEscapeAttack(); // 00215E7C
    void executeEscapeAttack(); // 002156B4
    void enterInSandPillar(); // 00215EA4
    void executeInSandPillar(); // 0021582C
    void exitInSandPillar(s32 next); // 00215E78
    void enterSeparate(); // 002158D8
    void executeSeparate(); // 00214C50
    void exitSeparate(s32 next); // 00215814
    void enterFall(); // 00214A40
    void exitFall(s32 next); // 00214990
    void executeTouchDown(); // 00215254
    void exitTouchDown(s32 next); // 00215AB8
    void enterRefrectWall(); // 00215E60
    void executeRefrectWall(); // 00215694
    void exitRefrectWall(s32 next); // 00215E5C
    void executeJump(); // 00216C60
    void createBodies(); // 0021529C
    void executeFall(); // 00216BD4
    void enterTouchDown(); // 00215AC8
    void enterJump(); // 00214A64
    void updateHopStartHeight(); // 002159EC

    StateMachine<EnemyHockBock> mStateMachine; // 8BC
    EnemyHockBockSandDiver mSandDiver; // 8E0
    u8 unk958[0x4];
    EnemyHockBockBody* mBodies; // 95C
    s32 mBodyNumMax; // 960
    s32 mFirstBody; // 964
    s32 mBodyNum; // 968
    EnemyHockBockBody mBodyBuffer[3]; // 96C
    sead::Vector3f mHeadOffset; // 9E4
    sead::Vector3f unk9F0; // 9F0
    sead::Vector3f mMoveDirection; // 9FC
    sead::Vector3f mHitDirection; // A08
    sead::Vector3f mStackDirection; // A14
    sead::Vector3f mGroundCheckEnd; // A20
    sead::Vector3f mGroundCheckStart; // A2C
    sead::Vector3f mModelPosition; // A38
    f32 mHopAcceleration; // A44
    f32 mHopSpeed; // A48
    f32 mHopStartHeight; // A4C
    Rail* mRail; // A50
    s32 mRailPointNum; // A54
    s32 mRailPoint; // A58
    s32 mNextRailPoint; // A5C
    f32 unkA60; // A60
    s32 mTargetAngle; // A64
    xlink::HandleELink mLandEffect; // A68
    s32 unkA70; // A70
    sead::Vector3f mNormalBodyOffset; // A74
    sead::Vector3f mNormalBodySize; // A80
    s32 mBodiesLeft; // A8C
    s32 mBulletNum; // A90
    Timer unkA94; // A94
    Timer mBounceTimer; // AA0
    Timer mStraightenTimer; // AAC
    Timer mInGroundTimer; // AB8
    Timer unkAC4; // AC4
    Timer mGroundCheckTimer; // AD0
    Timer mPushWaitTimer; // ADC
    Timer mHitWaitTimer; // AE8
    s32 mHopFrame; // AF4
    EnemyHockBockDelegate mOwnHitDelegate; // AF8
    EnemyHockBockDelegate mCollideDelegate; // B08
    EnemyHockBockDelegate mOwnPushFilter; // B18
    EnemyHockBockDelegate mGroundDelegate; // B28
    bool mHasBounced; // B38
    bool mHasPausedHopAnim; // B39
    bool mIsInRange; // B3A
    bool mIsStraightening; // B3B
    bool mIsGroundBelow; // B3C
    bool mStaysInSand; // B3D
    u8 unkB3E[0x2];
    sead::Vector3f mHopTarget; // B40
    u8 mBodyAnimFlags; // B4C
    u8 unkB4D[0x3];
};

extern s32 cActorId_EnemyHockBockBullet;
extern s32 sEnemyHockBockTurnMax;
extern sead::SafeString sEnemyHockBockAnimNames[6];
extern EnemyParam sEnemyHockBockParam;
extern sead::Vector3f sEnemyHockBockBulletOffset;
