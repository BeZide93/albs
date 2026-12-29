#pragma once

#include "Actor/Actor.hpp"
#include "Actor/ActorShapeTableGet.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class AttackCollider;
class Collider;
class CollisionShape;
class ContactDelegate;
class ContactInfo;
class EnemyBase;
class EnemyBee;
class EnemyDieKnockBack;
class EnemyExtraSphere;
class EnemyHockBock;
class EnemyParam;
class EnemyReaction;
class EnemyShapeIndices;
class GuardContact;
class HitAttr;
class HitChecker;
class LineHit;
class ModelResource;
class PackedColor;
class PulseColor;
struct S_0014FFEC;
struct S_002AAD94_0;
struct S_002AAD94_13C;
struct S_002AAD94_148;
struct S_002AAD94_18;
struct S_002AAD94_1C;
struct S_002AAD94_1C8;
struct S_002AAD94_1F4;
struct S_002AAD94_20;
struct S_002AAD94_28;
struct S_002AAD94_280;
struct S_002AAD94_28C;
struct S_002AAD94_298;
struct S_002AAD94_2A8;
struct S_002AAD94_2B0;
struct S_002AAD94_2B0_20;
struct S_002AAD94_2B8;
struct S_002AAD94_2B8_20;
struct S_002AAD94_C;
struct S_002AB92C;
struct S_002AB92C_34;
struct S_002AB92C_34_0;
struct S_002ABD44;
struct S_002ABD44_34;
struct S_002ABD44_34_0;
struct S_002AD730;
struct S_002AD730_34;
struct S_002AE620;
struct S_002AF530;
struct S_003248F0;
struct S_004F4A50;
struct S_004F7CE4_0;
struct S_004F7CE4_804;
struct S_004F7E20;
struct S_004F81F0;
struct S_004F8200;
struct S_004F8200_430;
struct S_004F93D8;
struct S_004F93D8_2D0;
struct S_004F93D8_424;
struct S_004F93D8_42C;
struct S_004F93D8_430;
struct S_004F93D8_434;
struct S_004FAE78;
struct S_004FAF00;
struct S_004FAFA0;
struct S_004FAFAC;
struct S_004FBA3C;
struct S_004FC510_0;
struct S_004FC5F8;
struct S_004FC798;
struct S_004FC798_20;
struct S_004FCEDC;
struct S_004FCEDC_0;
struct S_004FCF20;
struct S_004FCFC8_8EC;
struct S_004FD068;
struct S_004FD068_0;
struct S_004FD130;
struct S_004FD348;
struct S_004FD348_;
struct S_005210AC;
struct S_00542AB4;
struct S_00581B58;
struct S_00581B58_38;
struct S_0058A7F4;
struct S_0058A7F4_430;
struct S_0058ADE0;
class Shadow;
class SoundHandle;
namespace xlink { class EventELink; }

// The last knock back of an enemy that has no life left, or how it is flattened.
// 0x64 bytes, as far as is known
class EnemyDieKnockBack
{
public:
    EnemyDieKnockBack(); // 002AC790

    Timer mTimer; // 0
    Timer mTurnTimer; // C
    sead::Vector3f mEndVelocity; // 18
    s32 mTurnAngle; // 24
    Timer mFlatEndTimer; // 28
    bool mIsFlatEnd; // 34
    u8 unk35[0x3];
    Timer mFlattenTimer; // 38
    sead::Vector3f mFlatOffset; // 44
    s8 mCurrentAnim; // 50
    s8 mAnim; // 51
    s8 mLandAnim; // 52
    u8 mFrames; // 53
    u8 mTurnFrames; // 54
    u8 mAnimBlend; // 55
    bool mTurnsAway; // 56
    u8 unk57; // 57
    f32 mSpeed; // 58
    f32 mEndSpeed; // 5C
    u16 mTurnMask; // 60
    u8 unk62[0x2];
};

// What an enemy does after a hit, a fall or an attack that was blocked: a state machine next to the enemy's own.
// 0x2c4 bytes, as far as is known
class EnemyReaction
{
public:
    EnemyReaction(EnemyBase* enemy); // 002B2590
    bool update(); // 002B2018
    bool canReact(); // 00542B24
    bool isStunned(); // 00542A9C
    void begin(); // 002AE780
    void startStun(s32 frames, s32 a2); // 002AD550
    void updateStun(); // 002AB3E0
    void enterNone(); // 002ABD44
    void executeNone(); // 002AB3DC
    void enterSandPillarLiftUp(); // 002AF688
    void executeSandPillarLiftUp(); // 002AEB10
    void exitSandPillarLiftUp(EnemyReactionKind next); // 002AF644
    void enterAttackBack(); // 002ADF60
    void exitAttackBack(EnemyReactionKind next); // 002ADF54
    void enterBoyoyon(); // 002ACBAC
    void enterIceFreeze(); // 002AD758
    void executeIceFreeze(); // 002ABFDC
    void exitIceFreeze(EnemyReactionKind next); // 002AD6C0
    void enterHammerShockFreeze(); // 002AF894
    void executeHammerShockFreeze(); // 002AEEB4
    void exitHammerShockFreeze(EnemyReactionKind next); // 002AF84C
    void enterTornadoFreeze(); // 002AF168
    void executeTornadoFreeze(); // 002AD8FC
    void exitTornadoFreeze(EnemyReactionKind next); // 002AEDC0
    void enterBoomerangHookshotFreeze(); // 002B1710
    void executeBoomerangHookshotFreeze(); // 002B0514
    void enterZeroKnockBack(); // 002AF4DC
    void executeZeroKnockBack(); // 002ADDA0
    void exitZeroKnockBack(EnemyReactionKind next); // 002AEE8C
    void enterSmallKnockBack(); // 002AF59C
    void executeSmallKnockBack(); // 002ADF78
    void exitSmallKnockBack(EnemyReactionKind next); // 002AF570
    void enterKnockBack(); // 002AD8A0
    void executeKnockBack(); // 002AC268
    void exitKnockBack(EnemyReactionKind next); // 002AD730
    void enterBigKnockBack(); // 002AE9F8
    void executeBigKnockBack(); // 002ACE08
    void exitBigKnockBack(EnemyReactionKind next); // 002AE9B8
    void enterIceKnockBack(); // 002AEA54
    void exitIceKnockBack(EnemyReactionKind next); // 002AE9E0
    void enterLaunch(); // 002AC514
    void executeLaunch(); // 002AAD94
    void exitLaunch(EnemyReactionKind next); // 002AC420
    void enterSinkingSand(); // 002AE460
    void executeSinkingSand(); // 002ACBC4
    void exitSinkingSand(EnemyReactionKind next); // 002AE14C
    void enterFall(); // 002AB978
    void executeFall(); // 002B20B0
    void exitFall(EnemyReactionKind next); // 002AB828
    void enterComeback(); // 002ACF44
    void executeComeback(); // 002AB61C
    void exitComeback(EnemyReactionKind next); // 002ACE74
    void enterDalianFaint(); // 002AE1BC
    void executeDalianFaint(); // 002AC924
    void exitDalianFaint(EnemyReactionKind next); // 002AE0B0
    void enterDrinkPurple(); // 002AE214
    void executeDrinkPurple(); // 002AC998
    void exitDrinkPurple(EnemyReactionKind next); // 002AE0BC
    void enterSpecialDieKnockBack(); // 002B0584
    void executeSpecialDieKnockBack(); // 002AF63C
    void enterSandRodFaint(); // 002AEA9C
    void executeSandRodFaint(); // 002AD088
    void exitSandRodFaint(EnemyReactionKind next); // 002AE9EC
    void enterShadowLinkFaint(); // 002AF624
    void executeShadowLinkFaint(); // 002AE550
    void exitShadowLinkFaint(EnemyReactionKind next); // 002AF618
    void enterIceBreak(); // 004FB274
    void executeIceBreak(); // 002AB948
    void exitIceBreak(EnemyReactionKind next); // 002ACEE4
    void enterHammerBreak(); // 002AE274
    void executeHammerBreak(); // 002ACA04
    void exitHammerBreak(EnemyReactionKind next); // 002AE0E8
    void enterHammerFlatDie(); // 002AF108
    void executeHammerFlatDie(); // 002B074C
    void exitHammerFlatDie(EnemyReactionKind next); // 002AED7C
    void end(EnemyReactionKind next); // 002ADE0C
    void notifyStart(EnemyReactionKind reaction, s8 kind, s32 element, s32 a4); // 002ADFE4
    void notifyEnd(EnemyReactionKind reaction, EnemyReactionKind next, s8 kind, u8 element, s32 clearColor); // 002AD658
    void updateKnockBack(s32 shakeFrames, s32 stunFrames, s32 comesBack, f32 wallRate, s32 wasStunned); // 002AFEF0
    void startKnockBack(EnemyReactionKind reaction, s32 frames, bool wasStunned, f32 speed); // 002B0D7C
    bool tryFallWhileStunned(); // 002B1470
    bool tryFall(s32 struggles, sead::Vector3f* position, bool a3, s32 checksAround); // 002AD0E4
    void clearStun(s32 restoresAttack); // 002ABDB0
    bool start(EnemyReactionKind reaction, HitInfo* hit, sead::Vector3f* direction, u8 damage, s32 angle, s32 force); // 002ABDE8
    void endEffects(); // 002AC2D4
    void startEffect(EnemyDamage* damage, s32 a2, s32 a3); // 002AFA70
    void slowAtWall(f32 rate); // 002AC858
    void checkStunned(); // 002AED24
    void finishFrame(s32 checksFall, s32 comesBack); // 002ACD14
    void setFallAnim(s16 anim); // 002AED70
    void setLaunchAnim(s16 anim, s8 rotation); // 002AF604
    void setFreezeFrames(s32 freezeFrames, s32 comebackFrames); // 002AFECC
    void setDieKnockBack(s8 anim, s8 landAnim, s32 turnFrames, f32 speed, f32 endSpeed, s32 frames, bool turnsAway, s32 turnMask); // 002B06B8
    void setDieTurn(s32 frames, s32 mask, bool turnsAway); // 002B1448
    void setKnockBackTurn(s32 frames, s32 mask); // 002B1FBC
    void setDieAnimBlend(u8 frames); // 002B1FE4
    void setKnockBackAnimBlend(u8 frames); // 002B1FFC
    bool getStunSwing(s32* size, s32* angle); // 00542AB4
    void executeBoyoyon(); // 002AB2B4
    void executeAttackBack(); // 002AC3FC
    void executeIceKnockBack(); // 002ACF20
    void exitNone(EnemyReactionKind next); // 002AB92C
    void exitBoyoyon(EnemyReactionKind next); // 002B05E4
    void exitSpecialDieKnockBack(EnemyReactionKind next); // 002B1638
    void exitBoomerangHookshotFreeze(EnemyReactionKind next); // 002B1704
    void endKnockBack(EnemyReactionKind reaction, EnemyReactionKind next); // 002B05F0
    void endDieKnockBack(EnemyReactionKind reaction, EnemyReactionKind next); // 002B1644
    void updateDieKnockBack(EnemyReactionKind reaction); // 002B0754
    void startDieKnockBack(EnemyReactionKind reaction, f32 rate); // 002B193C
    bool canStart(EnemyReactionKind reaction); // 00542AE4
    void setHammerShockGravity(f32 gravity); // 002B04FC

    StateMachine<EnemyReaction> mStateMachine; // 0
    u8 mStep; // 24
    u8 unk25[0x3];
    Timer mTimer; // 28
    EnemyBase* mEnemy; // 34
    u16 mFlags; // 38
    u8 unk3A; // 3A
    u8 unk3B[0x1];
    sead::Vector3f mVelocity; // 3C
    sead::Vector3f mScale; // 48
    s32 mFlatAngle; // 54
    sead::Vector3f mFlatScale; // 58
    bool mIsFlat; // 64
    u8 unk65[0x3];
    s32 mAngleOffset; // 68
    s32 mAngleSpeed; // 6C
    sead::Vector3f mOffset; // 70
    Timer mBlinkTimer; // 7C
    f32 mSavedPushRate; // 88
    s32 mSavedCollisionMask; // 8C
    s32 mStartAngle; // 90
    sead::Vector3f mStartPlayerPosition; // 94
    f32 mSavedScale; // A0
    bool mWasStunned; // A4
    u8 unkA5[0x3];
    EnemyDamage mNextDamage; // A8
    EnemyDamage mDamage; // EC
    Timer mTurnTimer; // 130
    Timer mAnimTimer; // 13C
    Timer mKnockBackTimer; // 148
    s32 mTurnAngle; // 154
    u8 mTurnFrames; // 158
    u8 mKnockBackAnimBlend; // 159
    u8 unk15A[0x2];
    s32 mKnockBackAnim; // 15C
    u16 mTurnMask; // 160
    u8 unk162[0x2];
    f32 mFaintKnockBackRate; // 164
    Timer mLaunchEndTimer; // 168
    s32 mLaunchPitch; // 174
    f32 mLaunchHeight; // 178
    f32 unk17C; // 17C
    Timer mLaunchLandTimer; // 180
    s16 mLaunchAnim; // 18C
    s8 mLaunchRotation; // 18E
    u8 unk18F[0x1];
    f32 mHammerShockGravity; // 190
    Timer mTornadoEndTimer; // 194
    u16 mTornadoFrames; // 1A0
    u16 mTornadoFrame; // 1A2
    bool mIsTornadoStun; // 1A4
    u8 unk1A5[0x3];
    f32 mTornadoGravity; // 1A8
    s32 mFallPitch; // 1AC
    f32 mFallStartHeight; // 1B0
    sead::Vector3f mFallPosition; // 1B4
    f32 mFallGroundHeight; // 1C0
    u8 mFallKind; // 1C4
    u8 unk1C5[0x3];
    Timer mFallMoveTimer; // 1C8
    Timer mFallShrinkTimer; // 1D4
    u16 mFallFrames; // 1E0
    s16 mFallAnim; // 1E2
    f32 mFallCheckHeight; // 1E4
    bool mIsFallChecked; // 1E8
    u8 unk1E9[0x3];
    s32 mShakeAngle; // 1EC
    f32 mShakeRate; // 1F0
    EnemyDieKnockBack mDieKnockBack; // 1F4
    sead::Vector3f mSandPillarPosition; // 258
    s8 mSandPillarAnim; // 264
    s8 mSandPillarEndAnim; // 265
    bool mIsSandPillarEnd; // 266
    u8 unk267[0x1];
    Timer mStunTimer; // 268
    f32 mStunSwingRate; // 274
    s32 mStunSwingAngle; // 278
    s32 mStunSwingSize; // 27C
    Timer mIceBreakTimer; // 280
    Timer mIceReactTimer; // 28C
    Timer mIceColorTimer; // 298
    u16 mFreezeFrames; // 2A4
    u16 mComebackFrames; // 2A6
    xlink::EventELink* mStunEffect; // 2A8
    s32 mStunEffectId; // 2AC
    xlink::EventELink* mFireEffect; // 2B0
    s32 mFireEffectId; // 2B4
    xlink::EventELink* mDeathEffect; // 2B8
    s32 mDeathEffectId; // 2BC
    u16 mFrame; // 2C0
    u8 unk2C2[0x2];
};

// 0xc bytes, as far as is known
struct S_0014FFEC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// What a line from castLine hit.
// 0x20 bytes, as far as is known
class LineHit
{
public:
    LineHit(); // 004F8738

    sead::Vector3f mPosition; // 0
    sead::Vector3f mNormal; // C
    f32 mRate; // 18
    s32 mActorId; // 1C
};

// 0x50 bytes, as far as is known
struct S_004FC510_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x38 bytes, as far as is known
struct S_002AB92C
{
    u8 unk0[0x34];
    S_002AB92C_34* unk34; // 34
};

// 0x68 bytes, as far as is known
struct S_002AB92C_34_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
};

// 0x118 bytes, as far as is known
struct S_002ABD44
{
    u8 unk0[0x34];
    S_002ABD44_34* unk34; // 34
    u8 unk38[0xd9];
    u8 unk111; // 111
    u8 unk112[0x4];
    u8 unk116; // 116
    u8 unk117[0x1];
};

// 0x8a0 bytes, as far as is known
struct S_002ABD44_34
{
    S_002ABD44_34_0* unk0; // 0
    u8 unk4[0x59c];
    s32 unk5A0; // 5A0
    u8 unk5A4[0x2f8];
    u8 unk89C; // 89C
    u8 unk89D[0x3];
};

// 0x64 bytes, as far as is known
struct S_002ABD44_34_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x114 bytes, as far as is known
struct S_002AD730
{
    u8 unk0[0x34];
    S_002AD730_34* unk34; // 34
    u8 unk38[0x4];
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    u8 unk48[0xc8];
    s8 unk110; // 110
    s8 unk111; // 111
    u8 unk112[0x2];
};

// 0x50a bytes, as far as is known
struct S_002AD730_34
{
    u8 unk0[0x508];
    s16 unk508; // 508
};

// 0x50 bytes, as far as is known
struct S_004F7CE4_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0xc bytes, as far as is known
struct S_002AE620
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002AF530
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x5a0 bytes, as far as is known
struct S_0058A7F4
{
    u8 unk0[0x324];
    EventPlayer unk324; // 324
    u8 unk364[0xcc];
    S_0058A7F4_430* unk430; // 430
    S_0058A7F4_430* unk434; // 434
    u8 unk438[0x7d];
    u8 unk4B5; // 4B5
    u8 unk4B6[0xe6];
    s32 unk59C; // 59C
};

// 0x4 bytes, as far as is known
struct S_002AAD94_0
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_002AAD94_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x108 bytes, as far as is known
struct S_002AAD94_18
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    f32 unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    f32 unk88; // 88
    f32 unk8C; // 8C
    f32 unk90; // 90
    f32 unk94; // 94
    f32 unk98; // 98
    f32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    f32 unkA8; // A8
    f32 unkAC; // AC
    f32 unkB0; // B0
    f32 unkB4; // B4
    f32 unkB8; // B8
    f32 unkBC; // BC
    f32 unkC0; // C0
    f32 unkC4; // C4
    f32 unkC8; // C8
    f32 unkCC; // CC
    f32 unkD0; // D0
    f32 unkD4; // D4
    f32 unkD8; // D8
    f32 unkDC; // DC
    f32 unkE0; // E0
    f32 unkE4; // E4
    f32 unkE8; // E8
    f32 unkEC; // EC
    f32 unkF0; // F0
    f32 unkF4; // F4
    f32 unkF8; // F8
    f32 unkFC; // FC
    f32 unk100; // 100
    f32 unk104; // 104
};

// 0x524 bytes, as far as is known
struct S_003248F0
{
    u8 unk0[0x520];
    GuardContact* unk520; // 520
};

// 0x975 bytes, as far as is known
struct S_004F4A50
{
    u8 unk0[0x974];
    u8 unk974; // 974
};

// 0x10 bytes, as far as is known
class EnemyExtraSphere
{
public:
    EnemyExtraSphere(); // 004F7DFC

    f32 mRadius; // 0
    sead::Vector3f mOffset; // 4
};

// 0xaf0 bytes, as far as is known
struct S_004F7E20
{
    u8 unk0[0x8bc];
    StateMachine<EnemyHockBock> unk8BC; // 8BC
    u8 unk8E0[0x208];
    s32 unkAE8; // AE8
    s32 unkAEC; // AEC
};

// 0x2a bytes, as far as is known
struct S_004F81F0
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x908 bytes, as far as is known
struct S_004F8200
{
    u8 unk0[0x3a0];
    s32 unk3A0; // 3A0
    u8 unk3A4[0x8c];
    S_004F8200_430* unk430; // 430
    u8 unk434[0x4d0];
    s32 unk904; // 904
};

// 0x1c8 bytes, as far as is known
struct S_004F93D8_2D0
{
    u8 unk0[0x18];
    ActorShapeTable unk18; // 18
};

// 0x654 bytes, as far as is known
struct S_004F93D8
{
    u8 unk0[0x14];
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    u8 unk20[0x34];
    s16 unk54; // 54
    u8 unk56[0x276];
    s32 unk2CC; // 2CC
    S_004F93D8_2D0* unk2D0; // 2D0
    u8 unk2D4[0xcc];
    HitAttr* unk3A0; // 3A0
    u8 unk3A4[0x7c];
    s32 unk420; // 420
    S_004F93D8_424* unk424; // 424
    s32 unk428; // 428
    S_004F93D8_42C* unk42C; // 42C
    S_004F93D8_430* unk430; // 430
    S_004F93D8_434* unk434; // 434
    u8 unk438[0x14];
    f32 unk44C; // 44C
    f32 unk450; // 450
    f32 unk454; // 454
    f32 unk458; // 458
    f32 unk45C; // 45C
    f32 unk460; // 460
    f32 unk464; // 464
    f32 unk468; // 468
    f32 unk46C; // 46C
    f32 unk470; // 470
    f32 unk474; // 474
    f32 unk478; // 478
    f32 unk47C; // 47C
    f32 unk480; // 480
    f32 unk484; // 484
    f32 unk488; // 488
    f32 unk48C; // 48C
    f32 unk490; // 490
    f32 unk494; // 494
    f32 unk498; // 498
    f32 unk49C; // 49C
    f32 unk4A0; // 4A0
    f32 unk4A4; // 4A4
    f32 unk4A8; // 4A8
    u8 unk4AC[0xc];
    f32 unk4B8; // 4B8
    f32 unk4BC; // 4BC
    f32 unk4C0; // 4C0
    f32 unk4C4; // 4C4
    f32 unk4C8; // 4C8
    u8 unk4CC[0x4c];
    S_004F93D8* unk518; // 518
    s32 unk51C; // 51C
    s32 unk520; // 520
    u8 unk524[0x4];
    S_004F93D8* unk528; // 528
    s32 unk52C; // 52C
    s32 unk530; // 530
    u8 unk534[0x4];
    S_004F93D8* unk538; // 538
    s32 unk53C; // 53C
    s32 unk540; // 540
    u8 unk544[0x4];
    S_004F93D8* unk548; // 548
    s32 unk54C; // 54C
    s32 unk550; // 550
    u8 unk554[0x48];
    s32 unk59C; // 59C
    u8 unk5A0[0x78];
    s32 unk618; // 618
    s32 unk61C; // 61C
    u8 unk620[0x32];
    u8 unk652; // 652
    u8 unk653[0x1];
};

// 0x5 bytes, as far as is known
class EnemyShapeIndices
{
public:
    s8 mAttack; // 0
    s8 mBody; // 1
    s8 mCollision; // 2
    s8 mAttack2; // 3
    s8 mBody2; // 4
};

// 0x8b8 bytes, as far as is known
struct S_004FAE78
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
    u8 unk3DC[0x1c4];
    s32 unk5A0; // 5A0
    u8 unk5A4[0x298];
    f32 unk83C; // 83C
    s32 unk840; // 840
    s32 unk844; // 844
    u8 unk848[0x6f];
    u8 unk8B7; // 8B7
};

// 0x8b8 bytes, as far as is known
struct S_004FAF00
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
    u8 unk3DC[0x1c4];
    s32 unk5A0; // 5A0
    u8 unk5A4[0x294];
    u16 unk838; // 838
    u8 unk83A[0x2];
    f32 unk83C; // 83C
    s32 unk840; // 840
    s32 unk844; // 844
    u8 unk848[0x6f];
    u8 unk8B7; // 8B7
};

// 0x4 bytes, as far as is known
class PulseColor
{
public:
    s32 unk0; // 0
};

// 0x87c bytes, as far as is known
struct S_004FAFA0
{
    u8 unk0[0x878];
    s32 unk878; // 878
};

// 0x882 bytes, as far as is known
struct S_004FAFAC
{
    u8 unk0[0x87f];
    u8 unk87F; // 87F
    u8 unk880; // 880
    u8 unk881; // 881
};

// 0x138 bytes, as far as is known
struct S_004FC798
{
    u8 unk0[0x20];
    S_004FC798_20* unk20; // 20
    u8 unk24[0x110];
    f32 unk134; // 134
};

// 0x8 bytes, as far as is known
struct S_004FC798_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xac bytes, as far as is known
struct S_004FCEDC
{
    S_004FCEDC_0* unk0; // 0
    u8 unk4[0xa4];
    u8 unkA8; // A8
    u8 unkA9[0x3];
};

// 0xac bytes, as far as is known
struct S_004FCF20
{
    u8 unk0[0x8c];
    s32 unk8C; // 8C
    s32 unk90; // 90
    u8 unk94[0x17];
    u8 unkAB; // AB
};

// 0x1c bytes, as far as is known
struct S_004FCFC8_8EC
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0xac bytes, as far as is known
struct S_004FD068
{
    S_004FD068_0* unk0; // 0
    u8 unk4[0xa4];
    u8 unkA8; // A8
    u8 unkA9[0x3];
};

// 0xac bytes, as far as is known
struct S_004FD130
{
    u8 unk0[0xa8];
    u8 unkA8; // A8
    u8 unkA9[0x3];
};

// 0xac bytes, as far as is known
struct S_004FD348_
{
    u8 unk0[0xa8];
    u8 unkA8; // A8
    u8 unkA9[0x3];
};

// 0x8 bytes, as far as is known
struct S_005210AC
{
    s32 unk0; // 0
    HitAttr* unk4; // 4
};

// 0x3c bytes, as far as is known
struct S_00581B58
{
    u8 unk0[0x38];
    S_00581B58_38* unk38; // 38
};

// 0xac bytes, as far as is known
struct S_0058ADE0
{
    s32 unk0; // 0
    u8 unk4[0xa4];
    u8 unkA8; // A8
    u8 unkA9[0x3];
};

// 0x4 bytes, as far as is known
struct S_002AB92C_34
{
    S_002AB92C_34_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002AAD94_280
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002AAD94_28C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002AAD94_298
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_002AAD94_2A8
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x1c];
    s32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_002AAD94_2B0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_002AAD94_2B0_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_002AAD94_2B0_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// 0x4 bytes, as far as is known
struct S_002AAD94_28
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002AAD94_13C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002AAD94_148
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002AAD94_1F4
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_002AAD94_2B8
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_002AAD94_2B8_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_002AAD94_2B8_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// 0x4 bytes, as far as is known
struct S_002AAD94_1C8
{
    u8 unk0[0x4];
};

// 0x108 bytes, as far as is known
struct S_002AAD94_20
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    f32 unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    f32 unk88; // 88
    f32 unk8C; // 8C
    f32 unk90; // 90
    f32 unk94; // 94
    f32 unk98; // 98
    f32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    f32 unkA8; // A8
    f32 unkAC; // AC
    f32 unkB0; // B0
    f32 unkB4; // B4
    f32 unkB8; // B8
    s32 unkBC; // BC
    f32 unkC0; // C0
    f32 unkC4; // C4
    f32 unkC8; // C8
    f32 unkCC; // CC
    f32 unkD0; // D0
    f32 unkD4; // D4
    f32 unkD8; // D8
    f32 unkDC; // DC
    f32 unkE0; // E0
    f32 unkE4; // E4
    f32 unkE8; // E8
    f32 unkEC; // EC
    f32 unkF0; // F0
    f32 unkF4; // F4
    f32 unkF8; // F8
    f32 unkFC; // FC
    f32 unk100; // 100
    f32 unk104; // 104
};

// 0x108 bytes, as far as is known
struct S_002AAD94_1C
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    s32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
    f32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    f32 unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    f32 unk88; // 88
    f32 unk8C; // 8C
    f32 unk90; // 90
    f32 unk94; // 94
    f32 unk98; // 98
    f32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    f32 unkA8; // A8
    f32 unkAC; // AC
    f32 unkB0; // B0
    f32 unkB4; // B4
    f32 unkB8; // B8
    f32 unkBC; // BC
    f32 unkC0; // C0
    f32 unkC4; // C4
    f32 unkC8; // C8
    f32 unkCC; // CC
    f32 unkD0; // D0
    f32 unkD4; // D4
    f32 unkD8; // D8
    f32 unkDC; // DC
    f32 unkE0; // E0
    f32 unkE4; // E4
    f32 unkE8; // E8
    f32 unkEC; // EC
    f32 unkF0; // F0
    f32 unkF4; // F4
    f32 unkF8; // F8
    f32 unkFC; // FC
    f32 unk100; // 100
    f32 unk104; // 104
};

// 0x4 bytes, as far as is known
struct S_00542AB4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004F7CE4_804
{
    s32* unk0; // 0
};

// 0x2a bytes, as far as is known
struct S_004F8200_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x30 bytes, as far as is known
struct S_004F93D8_424
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_004F93D8_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
    u8 unk2A[0x2];
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_004F93D8_42C
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_004F93D8_434
{
    u8 unk0[0x28];
    u16 unk28; // 28
    u8 unk2A[0x2];
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_004FBA3C
{
    s32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
};

// 0x138 bytes, as far as is known
struct S_004FCEDC_0
{
    u8 unk0[0x134];
    f32 unk134; // 134
};

// 0x168 bytes, as far as is known
struct S_004FD068_0
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

// 0x1c08 bytes, as far as is known
struct S_00581B58_38
{
    u8 unk0[0x1c04];
    f32 unk1C04; // 1C04
};

// 0x2a bytes, as far as is known
struct S_0058A7F4_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x8 bytes, as far as is known
struct S_004FC5F8
{
    s32 unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
};

// 0x4 bytes, as far as is known
struct S_004FD348
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
};

// What all enemies share: model, shapes, hits, reactions and the way they die.
// 0x8bc bytes, as far as is known
class EnemyBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(EnemyBase, Actor);
    EnemyBase(ActorParam* param, EnemyParam* enemyParam); // 004FD464
    ~EnemyBase(); // 004FDDB4
    virtual void init(); // 004F500C v14
    virtual void postCalc(s32 result); // 004F68AC v20
    virtual bool isInRange(); // 004FA0B8 v34
    virtual void onBound(); // 004FB158 v4C
    virtual f32 getAttackRate(bool isFirst); // 0058A45C v50
    virtual f32 getDamageRate(HitInfo* hit); // 004F81E4 v54
    virtual F3 getKnockBackDirection(EnemyReactionKind reaction, EnemyDamage* damage); // 0058A7E8 v58
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 004FC204 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 004FB204 v60
    virtual void onReactionEnd(EnemyReactionKind reaction, EnemyDamage* damage); // 004FB060 v64
    virtual f32 getKnockBackRate(EnemyReactionKind reaction, EnemyDamage* damage, s32* frames); // 0058AB68 v68
    virtual void onFocusStart(); // 004FC164 v6C
    virtual void onFocusEnd(); // 004FB404 v70
    virtual EnemyBase* onFocusPrepare(); // 004FB05C v74
    virtual bool kill(s32 dropsItem, u8 deathKind); // 004FD434 v78
    void changeHitAttr(Collider* collider, HitAttr* hitAttr); // 0014EE44
    s32 func_00150DEC(const sead::SafeString& a1, s32 a2); // 00150DEC
    void setFallAnim(s16 anim); // 002AED68
    void startInvalidEffect(sead::Vector3f* position, s32 attackKind); // 002AF530
    EnemyReaction* setLaunchAnim(s16 anim, s8 rotation); // 002AF5FC
    void setFreezeFrames(s32 freezeFrames, s32 comebackFrames); // 002AFEC4
    EnemyReaction* setDieTurn(s32 frames, s32 mask, bool turnsAway); // 002B1440
    void setKnockBackTurn(s32 frames, s32 mask); // 002B1FB4
    EnemyReaction* setDieAnimBlend(u8 frames); // 002B1FDC
    EnemyReaction* setKnockBackAnimBlend(u8 frames); // 002B1FF4
    s32 setAnim(s32 anim, s32 frames, bool changes); // 002F8DE4
    void func_002F90FC(); // 002F90FC
    void move(); // 004F48F0
    void vanish(s32 dropsItem); // 004F499C
    bool onCollide(ContactInfo* contact); // 004F4A68
    void updateVisibility(s32 isInRange); // 004F5174
    void updateCollision(); // 004F5588
    void updateModel(s32* angle, s32 isForced); // 004F5BD8
    void updateTimers(); // 004F6B28
    bool updateDamage(); // 004F70A8
    bool onGuardContact(ContactInfo* contact); // 004F7A60
    bool filterPush(ContactInfo* contact); // 004F7BB8
    void updateCollisionRadius(); // 004F7D3C
    bool onHit(ContactInfo* contact); // 004F7E8C
    bool filterHit(ContactInfo* contact); // 004F8254
    void die(s8 dropItem); // 004F8638
    bool die(s32 vanishes, s32 dropsItem, s32 isForced); // 004F8660
    void setPlayerLook(u8 kind, f32 distance); // 004F86FC
    void setAttackDelegate(ContactDelegate* delegate); // 004F871C
    void createModel(s32 modelFlags, s32 modelIndex, s32 resourceIndex, s32 partFlags); // 004F8774
    void setMoveKind(u8 kind); // 004F87F8
    void setExtraSphere(sead::Vector3f* offset, s32 index, f32 radius); // 004F8864
    void changeHitAttr(HitAttr* hitAttr); // 004F88A0
    bool checkReaction(s32 isReacting, u8* hasStarted); // 004F8998
    bool startReaction(EnemyReactionKind reaction); // 004F8DF4
    bool startReaction(EnemyReactionKind reaction, sead::Vector3f* hitPosition); // 004F8EA8
    void setColor(s8 isNormal); // 004F95A0
    s32 startDeathEffect(s32 deathKind, s32 material); // 004F9728
    void startInvalidEffect(HitInfo* hit); // 004F9FC4
    s32 playReflectSound(s32 attackKind, s32 isThrown); // 004FA124
    void disableCodes5And6(); // 004FA890
    bool playMaterialAnim(s32 anim, s32 isForced); // 004FAB60
    bool playAnim(s32 anim, s32 blend, s32 force); // 004FABDC
    void addMaterialAnim(s32 index, const sead::SafeString& name); // 004FAC70
    void addAnim(s32 index, const sead::SafeString& name); // 004FACA4
    void updateMaterialAnim(s32 a1); // 004FACD4
    void updateAnim(); // 004FAD10
    void disableAttack(); // 004FAD90
    void setEffectHeight(f32 height); // 004FAFDC
    void disablePush(); // 004FB024
    void setMaterialAnimFrame(f32 frame); // 004FB070
    void setAnimFrame(f32 frame); // 004FB0A4
    bool stopFall(f32* speed); // 004FB0D8
    void setSandPillarAnims(s8 anim, s8 endAnim); // 004FB148
    void createMaterialAnim(s32 num); // 004FB30C
    void createAnim(u16 num); // 004FB344
    void startMaterialAnim(); // 004FB408
    void startAnim(); // 004FB468
    void setMaterialAnimSpeed(f32 speed); // 004FB4C4
    void setAnimSpeed(f32 speed); // 004FB4E0
    EnemyReactionKind chooseReaction(HitInfo* hit); // 004FB4FC
    EnemyReaction* setDieKnockBack(s8 anim, s8 landAnim, s32 turnFrames, f32 speed, f32 endSpeed, s32 frames, bool turnsAway, s32 turnMask); // 004FBA18
    void setInvincible(s32 attackKind, s32 element); // 004FBA3C
    void makeItemHit(HitInfo* hit, s32 hurts, s32 isPotion); // 004FBD44
    bool changeAnim(s32 anim, s32 blend, s32 force); // 004FC07C
    void setFaintKnockBackRate(f32 rate); // 004FC168
    void setKnockBackAnim(s32 anim, s32 turnFrames, s32 turnMask); // 004FC218
    void showHit(HitInfo* hit, s32 frames, s32 a3, s32 onlyKnockBacks); // 004FC244
    void enableAttack(); // 004FC570
    void setAnimBlend(u8 frames); // 004FC5EC
    void setLife(s32 life); // 004FC78C
    void clearIceColor(); // 004FD0B4
    bool isOnGround(); // 00521060
    bool isInOwnRoom(s32* room); // 005210AC
    bool isInHeight(f32 height, f32 offset); // 0052114C
    bool isFrozen(); // 0058A1F4
    f32 getLifeRate(); // 0058A404
    bool isModelVisible(); // 0058A44C
    s32 getLifeMax(); // 0058A468
    bool checkChance(s32 percent); // 0058A474
    void applyAttackRate(Collider* attack); // 0058A6B0
    f32 getEffectHeight(s32 attackKind); // 0058A77C
    bool isAnimEnd(); // 0058A8F0
    f32 getAnimFrame(); // 0058AA40
    s32 getAnim(); // 0058AB74
    f32 getMaterialAnimFrameMax(); // 0058AC14
    f32 getAnimFrameMax(); // 0058AC38
    bool isAnimFrame(f32 frame); // 0058ACC8
    void enablePush(); // 004FC178
    bool wasFrozen(); // 0058A43C
    void reduceLife(s32 damage); // 004F5150
    void updateOwnModel(); // 004F7CE4
    void createShapes(EnemyShapeIndices* shapes); // 004F9A2C
    void takeDalian(sead::Vector3f* position, f32 range); // 004FAE78
    void takePotion(s32 damage, sead::Vector3f* position, f32 range); // 004FAF00
    void setPulseColor(PulseColor* color); // 004FAFA0
    void setFastPulseFrames(u8 rise, u8 fall, u8 pause); // 004FAFAC
    void shrinkCollision(); // 004FB064
    f32 getMaterialAnimFrame(); // 0058AA1C
    bool isMaterialAnimEnd(); // 0058A880
    void pauseAttack(); // 004FB2F0
    void resumeAttack(); // 004FBCC0
    void bindMaterialAnim(s32 index, ActorModel* model); // 004FB35C
    void setTornadoInvincible(s32 frames); // 004FC18C
    void setFireInvincible(s32 frames); // 004FC510
    void setIceColor(); // 004FD268
    bool isPlayerInHeight(f32 offset); // 00521100
    bool isBeeTarget(); // 0058A168
    bool isInView(f32 margin); // 0058AD80
    bool isHitBodyPlain(); // 0058A9D8
    s32* getHitBodyFlags(); // 0058A7F4
    F3 takeHitWithoutReaction(); // 004FBF58
    static sead::Vector3f* getPlayerPosition(); // 00521040
    f32 getAnimSpeed(); // 0058AC78
    bool isAttackBlocked(); // 0058A960
    bool tryFall(s32 struggles, sead::Vector3f* position, bool a3, s32 checksAround); // 004FB208
    bool passesWhenSmall(s32 code, s32 material); // 004FB220
    void walkTo(sead::Vector3f* target, s32 maxTurn, f32 speed, f32 turnRate); // 0014FDC4
    bool isTouchingPlayer(); // 0058AB90
    HitChecker* createHitChecker(Actor* owner, s32 shapeIndex, HitAttr* hitAttr); // 004FA95C
    bool isAnimBlending(); // 0058AC9C
    bool changeMaterialAnim(s32 anim, bool isForced); // 004FBFBC
    void setPulseFrames(u8 rise, u8 fall, u8 pause); // 004FAB30
    void setCollisionRadius(f32 radius); // 004FAB0C
    AttackCollider* createAttackCollider(EnemyBase* owner, s32 shapeIndex, HitAttr* hitAttr, sead::Vector3f* position, bool isAdded); // 004FA614
    void addModel(ActorModel* model, u8 flags, f32 alpha); // 004FC1CC
    s32 getAnimLoopNum(); // 0058AC5C
    s32 getAnimBlend(s32 blendFrames); // 0058A870
    bool requestStun(sead::Vector3f* position); // 004F9408
    bool isShadowVisible(); // 0058A4A8
    void forceDie(s8 dropItem); // 004F864C
    EnemyReaction* setHammerShockGravity(f32 gravity); // 002B04F4
    void enableCodes5And6(); // 004FA114
    void requestFall(sead::Vector3f* position); // 004F9F40
    void updateAttackDirection(sead::Vector3f* velocity); // 004F9458
    bool isStunned(); // 00542A94
    bool hasFallenAlive(); // 0058A744
    void bindAnim(s32 anim, ActorModel* model); // 004FB370
    void setAnimEndFrame(f32 frame); // 004FB384
    bool onGuardContactThunk(ContactInfo* contact); // 004F7A5C

    ActorModel* mModel; // 40C
    Animator* mAnim; // 410
    s32 mAnimTime; // 414
    Animator* mMaterialAnim; // 418
    Shadow* mShadow; // 41C
    Collider* mAttack; // 420
    CollisionShape* mAttackShape; // 424
    Collider* mAttack2; // 428
    CollisionShape* mAttack2Shape; // 42C
    CollisionShape* mBodyShape; // 430
    CollisionShape* mBody2Shape; // 434
    GuardContact* mGuardContact; // 438
    HitInfo* mHit; // 43C
    EnemyBaseDelegate* mHitCallback; // 440
    EnemyBaseDelegate* mHitFilter; // 444
    EnemyBaseDelegate* mPushFilter; // 448
    sead::Vector3f mAttackOffset; // 44C
    sead::Vector3f mAttackSize; // 458
    sead::Vector3f mBodyOffset; // 464
    sead::Vector3f mBodySize; // 470
    sead::Vector3f mAttack2Offset; // 47C
    sead::Vector3f mAttack2Size; // 488
    sead::Vector3f mBody2Offset; // 494
    sead::Vector3f mBody2Size; // 4A0
    HitAttr* mBody2HitAttr; // 4AC
    HitAttr* mCheckedHitAttr; // 4B0
    u8 mCheckedBody; // 4B4
    u8 mHitBody; // 4B5
    u8 unk4B6[0x2];
    sead::Vector3f mCollisionOffset; // 4B8
    f32 mCollisionRadius; // 4C4
    f32 mCurrentCollisionRadius; // 4C8
    f32 mPushRate; // 4CC
    sead::Vector3f mUncorrectedPosition; // 4D0
    u8 mDeathKind; // 4DC
    u8 unk4DD[0x3];
    ModelResource* mResource; // 4E0
    sead::Vector3f mModelScale; // 4E4
    f32 mScale; // 4F0
    f32 mCurrentScale; // 4F4
    f32 mShadowScale; // 4F8
    s32 mAngleSpeed; // 4FC
    s32 mPitch; // 500
    s32 mPitchSpeed; // 504
    s16 mLife; // 508
    s16 mLifeMax; // 50A
    s16 mPrevLife; // 50C
    u16 mLifeBeforeFall; // 50E
    EnemyReaction* mReaction; // 510
    EnemyBaseDelegate mGuardDelegate; // 514
    EnemyBaseDelegate mHitDelegate; // 524
    EnemyBaseDelegate mHitFilterDelegate; // 534
    EnemyBaseDelegate mPushFilterDelegate; // 544
    EnemyBaseDelegate mCollisionDelegate; // 554
    sead::Vector3f mShadowOffset; // 564
    sead::Vector3f mModelOffset; // 570
    f32 mSinkOffset; // 57C
    f32 mTargetSinkOffset; // 580
    s32 mBodyMask; // 584
    s32 mPushMask; // 588
    s32 mCodeMask; // 58C
    sead::Vector3f mWallNormal; // 590
    s32 mEnemyFlags; // 59C
    s32 mStatus; // 5A0
    s32 mPrevStatus; // 5A4
    EnemyParts mParts; // 5A8
    u8 mDefaultAnimBlend; // 654
    u8 mAnimBlend; // 655
    bool mWasCollisionSmall; // 656
    bool mIsCollisionSmall; // 657
    Timer mHitEffectTimer; // 658
    Timer mBlinkTimer; // 664
    Timer mInvincibleTimer; // 670
    Timer mSpinInvincible; // 67C
    Timer mCutInvincible; // 688
    Timer mStabInvincible; // 694
    Timer mDashInvincible; // 6A0
    Timer mSwordBeamInvincible; // 6AC
    Timer mFireInvincible; // 6B8
    Timer mIceInvincible; // 6C4
    Timer mTornadoInvincible; // 6D0
    Timer mLanternInvincible; // 6DC
    Timer mShockWaveInvincible; // 6E8
    Timer mHammerInvincible; // 6F4
    Timer mHookShotInvincible; // 700
    Timer mBoomerangInvincible; // 70C
    Timer mNetInvincible; // 718
    Timer mSandRodInvincible; // 724
    Timer unk730; // 730
    Timer mStunTimer; // 73C
    EnemyExtraSphere mExtraSpheres[2]; // 748
    u8 mExtraSphereMask; // 768
    u8 unk769[0x3];
    u8 mSandPillarFrames; // 76C
    u8 unk76D[0x3];
    sead::Vector3f mSandPillarPosition; // 770
    s8 mHasNormalColor; // 77C
    s8 mStunAnim; // 77D
    s8 mStunSwing; // 77E
    bool mFloatsWhileStunned; // 77F
    s8 mDropItem; // 780
    u8 unk781[0x1];
    u16 mFaintFrames; // 782
    u16 mFaintFramesLeft; // 784
    s16 mCutInvincibleFrames; // 786
    s16 mStabInvincibleFrames; // 788
    u8 unk78A[0x2];
    sead::Vector3f mFallPosition; // 78C
    f32 mEffectHeight; // 798
    s32 mHookShotId; // 79C
    s32 mPullingHookShotId; // 7A0
    s32 mAttackerId; // 7A4
    sead::Vector3f mPushVelocity; // 7A8
    HitInfo mNewHit; // 7B4
    u8 mMoveKind; // 7FC
    u8 unk7FD[0x3];
    void* mOwnUpdateCollision; // 800
    void* mOwnUpdateModel; // 804
    void* mOwnModelPosition; // 808
    void* mOwnBodyShape; // 80C
    void* mOwnBody2Shape; // 810
    void* mOwnAttackShape; // 814
    void* mOwnAttack2Shape; // 818
    void* mOwnPlayAnim; // 81C
    void* mAfterAnim; // 820
    s32 mNormalColor; // 824
    bool mIsColorDirty; // 828
    bool mKeepsCameraFocus; // 829
    bool mIsAnimStarted; // 82A
    u8 unk82B[0x1];
    sead::Vector3f mStunPosition; // 82C
    u16 mPotionDamage; // 838
    u8 unk83A[0x2];
    sead::Vector3f mItemPosition; // 83C
    bool mIsBoss; // 848
    bool mIsCheckingExtraSpheres; // 849
    bool mIsInitialized; // 84A
    u8 unk84B[0x1];
    f32 mLookDistanceSq; // 84C
    u8 mLookKind; // 850
    u8 mFlashAlpha; // 851
    bool mIgnoresSameKind; // 852
    bool mStaysStunned; // 853
    f32 mDropHeight; // 854
    bool mHasDeathEffect; // 858
    u8 mPulseKind; // 859
    u8 mCurrentPulseKind; // 85A
    bool mIsPulsing; // 85B
    Timer mPulseIntervalTimer; // 85C
    Timer mPulseTimer; // 868
    s32 mPulseBaseColor; // 874
    s32 mPulseColor; // 878
    u8 mPulseRiseFrames; // 87C
    u8 mPulseFallFrames; // 87D
    u8 mPulsePauseFrames; // 87E
    u8 mFastPulseRiseFrames; // 87F
    u8 mFastPulseFallFrames; // 880
    u8 mFastPulsePauseFrames; // 881
    u8 unk882; // 882
    u8 unk883[0x1];
    sead::OffsetListHead mJointModels; // 884
    u8 mBreakMaterial; // 894
    u8 mIceReaction; // 895
    bool mIsBeeTarget; // 896
    u8 mReactionNum; // 897
    f32 mDieModelHeight; // 898
    bool mIsDying; // 89C
    bool mFallChecksAround; // 89D
    bool unk89E; // 89E
    bool unk89F; // 89F
    s32 mLastShockWaveId; // 8A0
    s32 mLastTornadoId; // 8A4
    sead::Vector3f mMovement; // 8A8
    bool mIsCheckingMainSphere; // 8B4
    bool mIsInDungeonGanon; // 8B5
    bool mIsOutsideDungeons; // 8B6
    bool mIsItemUsedByPlayer; // 8B7
    bool mIsInDungeonHera; // 8B8
    u8 unk8B9[0x3];
};

inline EnemyBase::~EnemyBase()
{

}

void createSwordReboundLight(sead::Vector3f* position, s32 variant); // 0014FF58
void func_0025B644(SoundHandle* a0); // 0025B644
EnemyReactionKind shiftKnockBack(EnemyReactionKind reaction, s32 steps, s32 allowsZero); // 002AB1CC
s32 getGroundKind(sead::Vector3f* position, f32* height, bool a2); // 002AB248
bool isKindInMask(u16* mask, s32 kind); // 002AB2D8
void playDamageSound(Actor* actor, EnemyDamage* damage); // 002ABEC8
bool isWithoutGround(sead::Vector3f* position); // 002ACC68
void startHitLight(EnemyDamage* damage); // 002ACC88
s32 getFreezeFrames(); // 002ACE00
void startStabEffect(Actor* actor, EnemyDamage* damage); // 002AE594
void startCutEffect(Actor* actor, EnemyDamage* damage, sead::Vector3f* position); // 002AE620
u8* getIceColor0(s32 a0); // 002AF82C
u8* getIceColor(s32 a0); // 002AF83C
f32 func_002B04E8(); // 002B04E8
s32 func_002B200C(s32 a0); // 002B200C
s32 func_002B2010(); // 002B2010
s32 func_004CB9BC(EnemyBee* a0); // 004CB9BC
s32 func_004CBAE0(EnemyBee* a0); // 004CBAE0
void moveCapsule(HitChecker* a0, sead::Vector3f* start, sead::Vector3f* end, f32 radius); // 004F766C
s32 func_004F7D10(); // 004F7D10
f32 getJumpSpeed(s32 frames, f32 gravity, f32 startHeight, f32 endHeight); // 004F8184
s32 getShapeCode(CollisionShape* shape); // 004F81F0
f32 getGravity(); // 004F898C
s32 playReflectSound(s32 attackKind, Actor* actor, sead::Vector3f* position, s32 isThrown); // 004F9880
PackedColor* getFlashColor(s32 isBoss); // 004FA000
F3 getHitDirection(sead::Vector3f* position, HitInfo* hit); // 004FA13C
F3 getHitDirection(sead::Vector3f* position, HitInfo* hit, s32 reaction, s32 attackerKind, sead::Vector3f* hitPosition, s32 attackKind, s32 swordKind); // 004FA174
void fallIntoWater(Actor* actor); // 004FB19C
f32 getHopScaleRate(); // 004FB1F8
void func_004FC788(); // 004FC788

extern s32 cActorId_EnemyPamet;
extern PackedColor sEnemyFlashColor;
extern PackedColor sBossFlashColor;
extern EnemyParam sEnemySoldierParam;
