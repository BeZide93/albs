#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/EnemyMediumGanonBossEvent.hpp"
#include "Actor/Boss/EnemyMediumGanonCameraDelegate.hpp"
#include "Actor/Boss/EnemyMediumGanonContactDelegate.hpp"
#include "Actor/Boss/EnemyMediumGanonJointCallback.hpp"
#include "Actor/Boss/EnemyMediumGanonWait.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/WallRingRay.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "Scene/ColorFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorBase;
class ActorModel;
class ActorParam;
class Animator;
class CameraParam;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class EnemyMediumGanonShadow;
class Event;
class HitAttr;
class HitInfo;
class ModelTexture;
class ObjFlatLightArrow;
class ObjMediumGanonBall;
class WallTracer;

// Yuga merged with Ganon: mArgs[1] is 1 in the last battle, else it is the first one, with the trident.
// 0x1270 bytes
class EnemyMediumGanon : public EnemyBase
{
public:
    enum State {
        cState_Appear1st = 0,
        cState_Appear2nd = 1,
        cState_Wait = 2,
        cState_Walk = 3,
        cState_Guard = 4,
        cState_AttackTsuki = 5,
        cState_AttackLongTsuki = 6,
        cState_AttackHarai = 7,
        cState_WarpToPlayer = 8,
        cState_WarpAway = 9,
        cState_WarpAway2nd = 10,
        cState_WarpAwayDark = 11,
        cState_ThrowTrident = 12,
        cState_RallyWait = 13,
        cState_ShootBall = 14,
        cState_PreHitBall = 15,
        cState_HitBall = 16,
        cState_ShootMBall = 17,
        cState_RallyMBall = 18,
        cState_ToWall = 19,
        cState_WallIn = 20,
        cState_WallWaitFirst = 21,
        cState_WallWait2 = 22,
        cState_WallWaitLast = 23,
        cState_WallSummons = 24,
        cState_WallAttack = 25,
        cState_WallJump = 26,
        cState_WallOut = 27,
        cState_WallOutLast = 28,
        cState_WallArrowEvent = 29,
        cState_Stun = 30,
        cState_StunLast = 31,
        cState_AttackMagic = 32,
        cState_Reaction = 33,
        cState_Die = 34,
    };

    SEAD_RTTI_OVERRIDE(EnemyMediumGanon, EnemyBase);
    EnemyMediumGanon(ActorParam* param); // 002F6A38
    ~EnemyMediumGanon(); // 002F8D50
    virtual void calc(); // 002F5D04 v1C
    virtual void postCalc(s32 result); // 002E8400 v20
    virtual void onEventCalc(Event* event); // 002F0830 v28
    virtual f32 getDamageRate(HitInfo* hit); // 002EB18C v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002F5A30 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002F5860 v60
    bool onBodyHit(ContactInfo* contact); // 002E7398
    bool filterBodyHit(ContactInfo* contact); // 002E781C
    bool guardArrow(ObjFlatLightArrow* arrow); // 002E8300
    bool reflectArrow(ObjFlatLightArrow* arrow); // 002E8870
    void enterDie(); // 002E8B04
    void executeWallOut(); // 002E8DF0
    void executeReaction(); // 002E958C
    void updateShadows(); // 002E9BFC
    bool onArrowHit(ContactInfo* contact); // 002E9F1C
    void updateWarpAwayBase(); // 002EAF58
    bool filterArrow(ContactInfo* contact); // 002EB04C
    void updateShapes(); // 002EBFB8
    s32 chooseWarpState(); // 002ECA34
    void exitWallOut(s32 next); // 002EDDC8
    void enterWallOut(); // 002EDF74
    void executeWallOutLast(); // 002EE164
    void disableContact(); // 002EEB98
    void updateRushEffect(); // 002EEBB8
    void exitReaction(s32 next); // 002EEFA8
    void enterReaction(); // 002EF088
    void updateInWall(); // 002F08B0
    void startQuake(s32 frames, f32 height, f32 degreesPerFrame); // 002F14EC
    void executeWallArrowEvent(); // 002F24D0
    void exitWallOutLast(s32 next); // 002F2C18
    void enterWallOutLast(); // 002F3120
    void enableContact(); // 002F3D28
    void updateDie2ndCamera(CameraParam* param, sead::Vector3f* at); // 002F46E8
    void exitWallArrowEvent(s32 next); // 002F4904
    void enterWallArrowEvent(); // 002F493C
    void placeHilda(); // 002F4A68
    void updateDie1stCamera(CameraParam* param, sead::Vector3f* at); // 002F4C24
    void setAlpha(f32 alpha); // 002F618C
    void executeDie(); // 002F61E4
    void getRushEffectPosition(sead::Vector3f* position, sead::Vector3f* normal, sead::Vector3f* direction); // 00548CC8
    static bool isSummonedSoldier(void* arg, ActorBase* actor); // 0058F918
    void enterAppear1st(); // 002F15B4
    void executeAppear1st(); // 002EA150
    void enterAppear2nd(); // 002F1688
    void executeAppear2nd(); // 002EA2F8
    void enterWait(); // 002E941C
    void executeWait(); // 002F65AC
    void enterWalk(); // 002E94F8
    void executeWalk(); // 002F6754
    void enterGuard(); // 002EA64C
    void executeGuard(); // 002E7408
    void enterAttackTsuki(); // 002F3034
    void executeAttackTsuki(); // 002ED8E0
    void exitAttackTsuki(s32 next); // 002F2BAC
    void enterAttackLongTsuki(); // 002F4CEC
    void executeAttackLongTsuki(); // 002F25E0
    void exitAttackLongTsuki(s32 next); // 002F4C78
    void enterAttackHarai(); // 002F2D44
    void executeAttackHarai(); // 002ECAFC
    void exitAttackHarai(s32 next); // 002F2B20
    void enterWarpToPlayer(); // 002F4124
    void executeWarpToPlayer(); // 002F026C
    void exitWarpToPlayer(s32 next); // 002F3DCC
    void enterWarpAway(); // 002EF20C
    void executeWarpAway(); // 002E985C
    void exitWarpAway(s32 next); // 002EF060
    void enterWarpAway2nd(); // 002F3334
    void executeWarpAway2nd(); // 002EE7C8
    void exitWarpAway2nd(s32 next); // 002F2D10
    void enterWarpAwayDark(); // 002F3FE8
    void executeWarpAwayDark(); // 002EFEBC
    void exitWarpAwayDark(s32 next); // 002F3DA4
    void enterThrowTrident(); // 002F3DF4
    void executeThrowTrident(); // 002EF340
    void exitThrowTrident(s32 next); // 002F3D4C
    void enterRallyWait(); // 002F176C
    void executeRallyWait(); // 002EA76C
    void exitRallyWait(s32 next); // 002F155C
    void enterShootBall(); // 002F187C
    void executeShootBall(); // 002EA7E4
    void exitShootBall(s32 next); // 002F1574
    void enterPreHitBall(); // 002F21F8
    void executePreHitBall(); // 002EB5A8
    void exitPreHitBall(s32 next); // 002F2188
    void enterHitBall(); // 002EDE88
    void executeHitBall(); // 002E8AA4
    void exitHitBall(s32 next); // 002EDDB0
    void enterShootMBall(); // 002F2300
    void executeShootMBall(); // 002EB8F4
    void exitShootMBall(s32 next); // 002F21B8
    void enterRallyMBall(); // 002F227C
    void executeRallyMBall(); // 002EB690
    void exitRallyMBall(s32 next); // 002F21A0
    void enterToWall(); // 002EB330
    void executeToWall(); // 002E7AEC
    void exitToWall(s32 next); // 002EB28C
    void enterWallIn(); // 002EB4B8
    void executeWallIn(); // 002E7F48
    void exitWallIn(s32 next); // 002EB308
    void enterWallWaitFirst(); // 002F461C
    void executeWallWaitFirst(); // 002F1B2C
    void exitWallWaitFirst(s32 next); // 002F45F4
    void enterWallWait2(); // 002F19C4
    void executeWallWait2(); // 002EA8F8
    void exitWallWait2(s32 next); // 002F158C
    void enterWallWaitLast(); // 002F3F1C
    void executeWallWaitLast(); // 002EF93C
    void exitWallWaitLast(s32 next); // 002F3D7C
    void enterWallSummons(); // 002F32D8
    void executeWallSummons(); // 002EE65C
    void exitWallSummons(s32 next); // 002F2CD8
    void enterWallAttack(); // 002F2474
    void executeWallAttack(); // 002EBA30
    void exitWallAttack(s32 next); // 002F21D0
    void enterWallJump(); // 002EF15C
    void executeWallJump(); // 002E9730
    void exitWallJump(s32 next); // 002EF024
    void enterStun(); // 002E9358
    void executeStun(); // 002F653C
    void exitStun(s32 next); // 002E92E0
    void enterStunLast(); // 002EF08C
    void executeStunLast(); // 002E96F0
    void exitStunLast(s32 next); // 002EEFAC
    void enterAttackMagic(); // 002F2F04
    void exitAttackMagic(s32 next); // 002F2B84
    void onBallHit(s32 index); // 002E73DC
    void updateRallyMove(bool avoidsPlayerX); // 002EC1B8
    bool updateFireAttack(); // 002EC700
    void onBallDelete(); // 002ECA9C
    s32 updateWaitAngle(bool isImmediate); // 002F3468
    s32 updateLastWaitAngle(bool isImmediate); // 002F4E50
    void createFlat(); // 002F36B4
    s32 chooseAction(s32 state); // 002F4260
    bool onFlatContact(ContactInfo* contact); // 002F4FD0
    void startDie(); // 002F5CBC
    ObjMediumGanonBall* getBall(s32 index); // 002F5CD4
    f32 getFloatHeight(); // 00548CB4
    s32 lerpByLife(s32 full, s32 empty); // 00548E78
    bool getWarpToPlayerPosition(sead::Vector3f* out); // 002E74DC
    bool getWarpAwayPosition(sead::Vector3f* out); // 002EAE8C
    void summonSoldiers(sead::Vector3f* position); // 002EEDBC
    bool getFarWarpPosition(sead::Vector3f* out); // 002F061C
    void updateWallCamera(CameraParam* param, sead::Vector3f* at); // 002F4594
    void updateAppear1stCamera(CameraParam* param, sead::Vector3f* at); // 002F5090
    void updateAppear2ndCamera(CameraParam* param, sead::Vector3f* at); // 002F5110
    void updateArrowCamera(CameraParam* param, sead::Vector3f* at); // 002F5304
    bool isInFront(sead::Vector3f* position, f32 range); // 00548B78
    bool getHandPosition(sead::Vector3f* out); // 00548E40
    void executeAttackMagic(); // 002ED420
    void onBallBreak(ObjMediumGanonBall* ball); // 002F5924

    ActorHeap mModelHeap; // 8BC
    ActorHeap mAnimHeap; // 8C0
    ActorHeap mMaterialAnimHeap; // 8C4
    StateMachine<EnemyMediumGanon> mStateMachine; // 8C8
    EnemyMediumGanonJointCallback mJointCallback; // 8EC
    EnemyMediumGanonShake mShake; // 930
    EnemyMediumGanonBossEvent mEvent; // 964
    EnemyMediumGanonWait mWait; // A6C
    HitAttr* mGuardHitAttr; // AEC
    u8 unkAF0[0x4];
    CollisionShape* mFlatShape; // AF4
    u8 unkAF8[0x8];
    Timer unkB00; // B00
    Timer mStateTimer; // B0C
    Timer mArrowEventTimer; // B18
    Timer mAttackTimer; // B24
    Timer unkB30; // B30
    Timer mGuardCheckTimer; // B3C
    Timer mArrowGuardTimer; // B48
    Timer mVsCameraTimer; // B54
    Timer unkB60; // B60
    Timer mLightChangeTimer; // B6C
    s32 mLightSet; // B78
    s32 mStep; // B7C
    s32 mTridentJoint; // B80
    s32 mHandJoint; // B84
    s32 mRootJoint; // B88
    f32 mWalkSpeed; // B8C
    f32 mAlpha; // B90
    f32 mFlatShapeHalfHeight; // B94
    f32 mGravity; // B98
    Timer mMoveTimer; // B9C
    sead::Vector3f mMoveStart; // BA8
    sead::Vector3f mMoveTarget; // BB4
    sead::Vector3f mWarpAwayBase; // BC0
    sead::Vector3f mVisiblePosition; // BCC
    sead::Vector3f mRecoilVelocity; // BD8
    sead::Vector3f mWallMoveStart; // BE4
    sead::Vector3f mWallMoveMiddle; // BF0
    sead::Vector3f mCameraFocus; // BFC
    f32 mCameraAddDistance; // C08
    sead::Vector3f unkC0C; // C0C
    f32 mEdgeDistance; // C18
    f32 mRecoilRate; // C1C
    s32 mStunStartLife; // C20
    s32 unkC24; // C24
    s32 mCameraStep; // C28
    s32 mCameraAngle; // C2C
    s32 mTargetCameraAngle; // C30
    s32 unkC34; // C34
    f32 mCameraDistance; // C38
    f32 mCameraStartDistance; // C3C
    Timer mCameraTimer; // C40
    sead::Vector3f mCameraAt; // C4C
    sead::Vector3f mQuakeOffset; // C58
    s32 mQuakeAngle; // C64
    s32 mQuakeSpeed; // C68
    f32 mQuakeHeight; // C6C
    f32 mTargetQuakeHeight; // C70
    Timer mQuakeTimer; // C74
    s32 unkC80; // C80
    s32 unkC84; // C84
    s32 mTargetAngle; // C88
    s32 mFloatPhase; // C8C
    s32 mTridentId; // C90
    s32 mBallIds[2]; // C94
    bool mIsHitByBall[2]; // C9C
    u8 unkC9E[0x2];
    s32 mGuardedArrowId; // CA0
    f32 mGuardedArrowSpeed; // CA4
    s32 mEventArrowId; // CA8
    s32 mCameraTagId; // CAC
    xlink::HandleELink mRushEffect; // CB0
    EnemyMediumGanonContactDelegate mBodyHitDelegate; // CB8
    EnemyMediumGanonContactDelegate mBodyFilterDelegate; // CC8
    EnemyMediumGanonContactDelegate mFlatContactDelegate; // CD8
    EnemyMediumGanonCameraDelegate mAppearCameraDelegate; // CE8
    EnemyMediumGanonCameraDelegate mWallCameraDelegate; // CF8
    EnemyMediumGanonCameraDelegate mDieCameraDelegate; // D08
    EnemyMediumGanonCameraDelegate mArrowCameraDelegate; // D18
    s32 mShadowNum; // D28
    s32 mShadowNumMax; // D2C
    EnemyMediumGanonShadow** mShadows; // D30
    void* mFreeShadows; // D34
    void* mShadowBuffer; // D38
    bool mIsBallHit; // D3C
    bool mIsDodging; // D3D
    u8 unkD3E[0x1];
    bool mWarpsInDark; // D3F
    bool mHasBlockedSword; // D40
    u8 unkD41; // D41
    u8 unkD42; // D42
    bool mIsFloating; // D43
    bool mHasGuardedArrow; // D44
    bool mIsSecondBattle; // D45
    u8 mStageChangeStep; // D46
    bool mSwingsRight; // D47
    u8 mPhase; // D48
    u8 unkD49[0x3];
    f32 mFloatHeight; // D4C
    f32 mFloatRate; // D50
    Timer mFireTimer; // D54
    s32 mFireStartWall; // D60
    s32 mFireWallOffset; // D64
    bool mIsFireForward; // D68
    u8 unkD69[0x3];
    s32 mFireRound; // D6C
    s32 mFireNum; // D70
    ColorFade mFade; // D74
    ActorHeap mFlatHeap; // DAC
    ActorHeap mTracerHeap; // DB0
    Animator* mFlatAnimator; // DB4
    Animator* mFlatLineAnimator; // DB8
    ActorModel* mFlatModel; // DBC
    ModelTexture* mFlatTexture; // DC0
    ActorModel* mWallModel; // DC4
    f32 mWallTextureOffset; // DC8
    WallTracer* mWallTracer; // DCC
    sead::Vector3f mPrevWallPosition; // DD0
    sead::Vector3f mWallPosition; // DDC
    sead::Vector3f mWallTarget; // DE8
    sead::Vector3f mPrevWallTarget; // DF4
    sead::Vector3f mWallOutPosition; // E00
    bool mIsOnWall; // E0C
    bool mIsFlatVisible; // E0D
    bool mIsInWall; // E0E
    u8 unkE0F[0x1];
    f32 mWallJumpHeight; // E10
    f32 mWallJumpSpeed; // E14
    f32 mRunSpeed; // E18
    f32 mWallSpeed; // E1C
    s32 mWalkPhase; // E20
    s32 mWaitAngle; // E24
    s32 mPlayerAngle; // E28
    bool mIsFlatMirrored; // E2C
    bool mIsArrowInFront; // E2D
    bool mIsArrowBehind; // E2E
    u8 unkE2F[0x1];
    WallRing mWallRing; // E30
    s32 mWall; // 1254
    Timer mWallInTimer; // 1258
    Timer mWallOutTimer; // 1264
};
