#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/EnemyDeguRockBossEvent.hpp"
#include "Actor/Boss/EnemyDeguRockCameraDelegate.hpp"
#include "Actor/Boss/EnemyDeguRockDelegate.hpp"
#include "Actor/Boss/EnemyDeguRockEmptyDelegate.hpp"
#include "Actor/Boss/EnemyDeguRockJointCallback.hpp"
#include "Actor/Boss/EnemyDeguRockModelDelegate.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class AttackCollider;
class CameraParam;
class ContactInfo;
class EnemyDamage;
class HitChecker;
class HitInfo;
class Shadow;

// Grinexx, the boss of Turtle Rock: first it swims in the lava (Lower), then it fights on the upper floor (Upper).
// 0xdb4 bytes
class EnemyDeguRock : public EnemyBase
{
public:
    enum State {
        cState_OpeningStart = 0,
        cState_OpeningLookMaguma = 1,
        cState_OpeningFloat = 2,
        cState_OpeningFloating = 3,
        cState_OpeningVibe = 4,
        cState_OpeningErupt = 5,
        cState_OpeningEruptFinish = 6,
        cState_OpeningEndWait = 7,
        cState_LowerWait = 8,
        cState_LowerNoFireMoveToTarget = 9,
        cState_LowerMoveToTarget = 10,
        cState_ToDive = 11,
        cState_DiveToCenter = 12,
        cState_Vibe = 13,
        cState_JumpToUpper = 14,
        cState_JumpToUpperEndWait = 15,
        cState_Wait = 16,
        cState_WalkToPlayer = 17,
        cState_PrepareSideStep = 18,
        cState_SideStep = 19,
        cState_SideStepAfter = 20,
        cState_PrepareCarapaceAttack = 21,
        cState_CarapaceAttack = 22,
        cState_CarapaceAttackAfter = 23,
        cState_PrepareHeadAttack = 24,
        cState_HeadAttack = 25,
        cState_HeadAttackAfter = 26,
        cState_PrepareBackStep = 27,
        cState_BackStep = 28,
        cState_BackStepAfter = 29,
        cState_PrepareStraightStep = 30,
        cState_StraightStep = 31,
        cState_StraightStepAfter = 32,
        cState_PrepareTurnStep = 33,
        cState_TurnStep = 34,
        cState_TurnStepAfter = 35,
        cState_PrepareHotBlast = 36,
        cState_HotBlast = 37,
        cState_HotBlastAttack = 38,
        cState_HotBlastAttackAfter = 39,
        cState_PrepareFaint = 40,
        cState_Faint = 41,
        cState_FaintAfter = 42,
        cState_Reaction = 43,
        cState_Die = 44,
        cState_DieAfter = 45,
    };

    SEAD_RTTI_OVERRIDE(EnemyDeguRock, EnemyBase);
    EnemyDeguRock(ActorParam* param); // 0020ECD0
    ~EnemyDeguRock(); // 00210CAC
    virtual void init(); // 00207940 v14
    virtual void calc(); // 0020E3E8 v1C
    virtual void postCalc(s32 result); // 002079F0 v20
    virtual f32 getAttackRate(bool isFirst); // 00530CC8 v50
    virtual f32 getDamageRate(HitInfo* hit); // 00208CD0 v54
    virtual F3 getKnockBackDirection(EnemyReactionKind reaction, EnemyDamage* damage); // 00530F44 v58
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0020DE84 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0020D4F4 v60
    virtual void onReactionEnd(EnemyReactionKind reaction, EnemyDamage* damage); // 0020CF2C v64
    virtual f32 getKnockBackRate(EnemyReactionKind reaction, EnemyDamage* damage, s32* frames); // 00531470 v68
    void updateShadows(); // 002084C4
    void updateHeadSwing(); // 0020BC84
    void addCameraFocus(); // 0020CE20
    void updateNoShape(); // 0020D4F0
    void doNothing(s32 a1); // 00207AD4
    void enterOpeningStart(); // 0020BA40
    void executeOpeningStart(); // 0020A2A4
    void exitOpeningStart(s32 next); // 0020B8F4
    void enterOpeningLookMaguma(); // 0020D144
    void executeOpeningLookMaguma(); // 0020C500
    void exitOpeningLookMaguma(s32 next); // 0020D000
    void enterOpeningFloat(); // 0020BA08
    void executeOpeningFloat(); // 0020A204
    void exitOpeningFloat(s32 next); // 0020B8F0
    void enterOpeningFloating(); // 0020CBAC
    void executeOpeningFloating(); // 0020B614
    void exitOpeningFloating(s32 next); // 0020CABC
    void enterOpeningVibe(); // 0020B5E0
    void executeOpeningVibe(); // 002098D0
    void exitOpeningVibe(s32 next); // 0020B4B4
    void enterOpeningErupt(); // 0020B9DC
    void executeOpeningErupt(); // 0020A0F0
    void exitOpeningErupt(s32 next); // 0020B8EC
    void enterOpeningEruptFinish(); // 0020D648
    void executeOpeningEruptFinish(); // 0020C9A0
    void exitOpeningEruptFinish(s32 next); // 0020D618
    void enterOpeningEndWait(); // 0020C93C
    void executeOpeningEndWait(); // 0020B430
    void exitOpeningEndWait(s32 next); // 0020C6C8
    void enterLowerWait(); // 0020AAB4
    void executeLowerWait(); // 00208C50
    void exitLowerWait(s32 next); // 0020AAB0
    void enterLowerNoFireMoveToTarget(); // 0020D01C
    void executeLowerNoFireMoveToTarget(); // 0020BE2C
    void exitLowerNoFireMoveToTarget(s32 next); // 0020DE08
    void enterLowerMoveToTarget(); // 0020D020
    void executeLowerMoveToTarget(); // 0020BE30
    void exitLowerMoveToTarget(s32 next); // 0020CF84
    void enterToDive(); // 00209174
    void executeToDive(); // 00207944
    void exitToDive(s32 next); // 00208E4C
    void enterDiveToCenter(); // 0020B978
    void executeDiveToCenter(); // 002099A8
    void exitDiveToCenter(s32 next); // 0020B8C8
    void enterVibe(); // 00207E54
    void executeVibe(); // 0020EBA0
    void exitVibe(s32 next); // 00207E14
    void enterJumpToUpper(); // 0020B568
    void executeJumpToUpper(); // 002092E0
    void exitJumpToUpper(s32 next); // 0020B47C
    void enterJumpToUpperEndWait(); // 0020D61C
    void executeJumpToUpperEndWait(); // 0020C970
    void exitJumpToUpperEndWait(s32 next); // 0020D588
    void enterWait(); // 00207EAC
    void executeWait(); // 0020EC8C
    void exitWait(s32 next); // 00207E2C
    void enterWalkToPlayer(); // 0020BBE4
    void executeWalkToPlayer(); // 0020A3B8
    void exitWalkToPlayer(s32 next); // 0020B930
    void enterPrepareSideStep(); // 0020CC0C
    void executePrepareSideStep(); // 0020B700
    void exitPrepareSideStep(s32 next); // 0020CAC8
    void enterSideStep(); // 00209CFC
    void executeSideStep(); // 00208174
    void exitSideStep(s32 next); // 00209B14
    void enterSideStepAfter(); // 0020BDC4
    void executeSideStepAfter(); // 0020AAEC
    void exitSideStepAfter(s32 next); // 0020BD88
    void enterPrepareCarapaceAttack(); // 0020DD58
    void executePrepareCarapaceAttack(); // 0020D3BC
    void exitPrepareCarapaceAttack(s32 next); // 0020DD3C
    void enterCarapaceAttack(); // 0020C704
    void executeCarapaceAttack(); // 0020AB50
    void exitCarapaceAttack(s32 next); // 0020C6AC
    void enterCarapaceAttackAfter(); // 0020DB78
    void executeCarapaceAttackAfter(); // 0020CA80
    void exitCarapaceAttackAfter(s32 next); // 0020DB6C
    void enterPrepareHeadAttack(); // 0020D1AC
    void executePrepareHeadAttack(); // 0020C59C
    void exitPrepareHeadAttack(s32 next); // 0020D004
    void enterHeadAttack(); // 0020B2A0
    void executeHeadAttack(); // 00208EB4
    void exitHeadAttack(s32 next); // 0020B114
    void enterHeadAttackAfter(); // 0020CB9C
    void executeHeadAttackAfter(); // 0020B4B8
    void exitHeadAttackAfter(s32 next); // 0020CAA8
    void enterPrepareBackStep(); // 0020CBD8
    void executePrepareBackStep(); // 0020B6B0
    void exitPrepareBackStep(s32 next); // 0020CAC0
    void enterBackStep(); // 00209B84
    void executeBackStep(); // 00207D20
    void exitBackStep(s32 next); // 00209AD4
    void enterBackStepAfter(); // 0020BD98
    void executeBackStepAfter(); // 0020AA0C
    void exitBackStepAfter(s32 next); // 0020BD7C
    void enterPrepareStraightStep(); // 0020DBA8
    void executePrepareStraightStep(); // 0020CDF8
    void exitPrepareStraightStep(s32 next); // 0020DB74
    void enterStraightStep(); // 0020BB1C
    void executeStraightStep(); // 0020A310
    void exitStraightStep(s32 next); // 0020B8FC
    void enterStraightStepAfter(); // 0020D390
    void executeStraightStepAfter(); // 0020C67C
    void exitStraightStepAfter(s32 next); // 0020D018
    void enterPrepareTurnStep(); // 0020CD44
    void executePrepareTurnStep(); // 0020B728
    void exitPrepareTurnStep(s32 next); // 0020CACC
    void enterTurnStep(); // 00209E24
    void executeTurnStep(); // 00208300
    void exitTurnStep(s32 next); // 00209B48
    void enterTurnStepAfter(); // 0020BDF4
    void executeTurnStepAfter(); // 0020AB28
    void exitTurnStepAfter(s32 next); // 0020BD8C
    void enterPrepareHotBlast(); // 0020CBE8
    void executePrepareHotBlast(); // 0020B6D8
    void exitPrepareHotBlast(s32 next); // 0020CAC4
    void enterHotBlast(); // 00209CC4
    void executeHotBlast(); // 00207E30
    void exitHotBlast(s32 next); // 00209B0C
    void enterHotBlastAttack(); // 0020C888
    void executeHotBlastAttack(); // 0020B140
    void exitHotBlastAttack(s32 next); // 004F6D98
    void enterHotBlastAttackAfter(); // 0020DB90
    void executeHotBlastAttackAfter(); // 0020CAD8
    void exitHotBlastAttackAfter(s32 next); // 0020DB70
    void enterPrepareFaint(); // 0020BADC
    void executePrepareFaint(); // 0020A2E8
    void exitPrepareFaint(s32 next); // 0020B8F8
    void enterFaint(); // 00208B50
    void executeFaint(); // 002078D0
    void exitFaint(s32 next); // 00208AA8
    void enterFaintAfter(); // 0020B260
    void executeFaintAfter(); // 00208E8C
    void exitFaintAfter(s32 next); // 0020B110
    void enterReaction(); // 00209CF8
    void executeReaction(); // 00207F20
    void exitReaction(s32 next); // 00209B10
    void enterDie(); // 00207A14
    void executeDie(); // 0020E7D0
    void exitDie(s32 next); // 00207A10
    void enterDieAfter(); // 00209C50
    void executeDieAfter(); // 00207DC8
    void exitDieAfter(s32 next); // 00209B08
    void createShadows(); // 00207AD8
    void startMoveToTarget(); // 0020DBB8
    void updateLavaAnims(); // 0020DDAC
    void startCounterattack(); // 0020E30C
    void startDie(); // 0020E3AC
    bool onCollide(ContactInfo* contact); // 0020E970
    bool filterPush(ContactInfo* contact); // 0020EB24
    bool onLavaContact(ContactInfo* contact); // 00207CA8
    void startLowerWait(s32 frames); // 0020B820
    void updateBody2Shape(); // 0020D698
    bool isAtFrontSide(sead::Vector3f* position); // 00530D08
    bool isPlayerInCorner(); // 00530E38
    void updateEventCamera(CameraParam* param, sead::Vector3f* at); // 00209298
    f32 calcNeckStretch(s32 frame, s32 topFrame, s32 endFrame, bool* outIsStretching); // 00531080
    bool checkWall(s32 angle, LineHit* hit, f32* distance); // 0053114C

    StateMachine<EnemyDeguRock> mStateMachine; // 8BC
    Animator* mLavaFlowAnimator; // 8E0
    Animator* mLavaMaterialAnimator; // 8E4
    AttackCollider* mEruptionAttack; // 8E8
    HitChecker* mEruptionHitChecker; // 8EC
    AttackCollider* mHotBlastAttack; // 8F0
    sead::Vector3f mEruptionScale; // 8F4
    sead::Vector3f mTargetPoints[8]; // 900
    s32 mTargetPointNum; // 960
    EnemyDeguRockDelegate mCollideDelegate; // 964
    EnemyDeguRockDelegate mFilterPushDelegate; // 974
    sead::Vector3f mTouchedNormal; // 984
    bool mTouchesWall; // 990
    u8 unk991[0x3];
    Timer mLowerWaitTimer; // 994
    Timer mWaitTimer; // 9A0
    EnemyDeguRockJointCallback mJointCallback; // 9AC
    EnemyDeguRockDelegate mLavaContactDelegate; // A3C
    EnemyDeguRockModelDelegate mBody2ShapeDelegate; // A4C
    EnemyDeguRockModelDelegate mNoShapeDelegate; // A5C
    u8 mStep; // A6C
    u8 unkA6D; // A6D
    u8 unkA6E[0x2];
    Timer mNoDamageTimer; // A70
    EnemyDeguRockBossEvent mEvent; // A7C
    sead::Vector3f mCameraAt; // B84
    s32 mHeadHitNum; // B90
    s8 mTargetPoint; // B94
    u8 unkB95[0x3];
    sead::Vector3f mTargetPosition; // B98
    bool mIsUpper; // BA4
    bool mIsOnUpperFloor; // BA5
    u8 unkBA6; // BA6
    u8 unkBA7[0x1];
    f32 mSwimSpeed; // BA8
    s32 mLowerHitNum; // BAC
    Timer mFireTimer; // BB0
    Timer mSpinStartTimer; // BBC
    s32 unkBC8; // BC8
    s32 mSpinMoveAngle; // BCC
    Timer mSpinMoveTimer; // BD0
    f32 mTargetSpinMoveRate; // BDC
    f32 mSpinMoveRate; // BE0
    f32 mSpinRate; // BE4
    Timer mSpinEndTimer; // BE8
    s32 unkBF4; // BF4
    sead::Vector3f mSpinTargetPosition; // BF8
    Timer mWalkTimer; // C04
    f32 mWalkSpeed; // C10
    u16 mPlayerFrontFrames; // C14
    u16 mPlayerBehindFrames; // C16
    u16 mPlayerNearFrames; // C18
    u16 mPlayerBesideFrames; // C1A
    u16 mPlayerFrontSideFrames; // C1C
    u16 unkC1E; // C1E
    bool mIsHeadWallChecked; // C20
    u8 unkC21[0x3];
    sead::Vector3f mHeadAttackTarget; // C24
    s32 mHeadAttackTurnSpeed; // C30
    f32 unkC34; // C34
    u8 mHeadAttackNum; // C38
    u8 unkC39[0x3];
    s32 mHeadAttackAngle; // C3C
    s32 mHeadAttackTargetAngle; // C40
    s32 mHeadAttacksLeft; // C44
    Timer unkC48; // C48
    bool mWavesNeck; // C54
    u8 unkC55[0x3];
    f32 mHeadAttackReach; // C58
    s32 unkC5C; // C5C
    Timer mRiseTimer; // C60
    Timer mFaintTimer; // C6C
    u8 unkC78; // C78
    u8 unkC79[0x3];
    sead::Vector3f mSideStepTarget; // C7C
    sead::Vector3f mStepLookPosition; // C88
    f32 mNeckStretch; // C94
    f32 mTargetNeckStretch; // C98
    s32 mTargetSwingAngle; // C9C
    s32 mTargetWaveSize; // CA0
    s32 mTargetWavePhase; // CA4
    u8 unkCA8[0x4];
    Timer mAirTimer; // CAC
    EnemyDeguRockEmptyDelegate mEmptyDelegate; // CB8
    xlink::HandleELink mStunEffect; // CC8
    sead::Vector3f mHeadSphereOffset; // CD0
    EnemyDeguRockModelDelegate mAfterAnimDelegate; // CDC
    sead::Vector3f mSpinHitNormal; // CEC
    sead::Vector3f mSpinHitPosition; // CF8
    bool mHasSpinHitLava; // D04
    u8 unkD05[0x3];
    s32 mStepTiltPhase; // D08
    sead::Vector3f mDefaultBodySize; // D0C
    bool mTurnsInPlace; // D18
    bool mIsHotBlastDue; // D19
    bool mAttacksAfterBackStep; // D1A
    u8 unkD1B[0x1];
    s32 mCameraShakePhase; // D1C
    f32 mCameraShakeSize; // D20
    sead::Vector3f mShakenCameraAt; // D24
    sead::Vector3f mCameraStartAt; // D30
    xlink::HandleELink mEruptionEffect; // D3C
    Animator* mEndAnimator; // D44
    ActorHeap mAnimHeap; // D48
    Timer mDiveTimer; // D4C
    ActorModel* mShadowModel; // D58
    EnemyDeguRockCameraDelegate mCameraDelegate; // D5C
    s32 mCameraStartAngle; // D6C
    s32 mCameraAngleOffset; // D70
    ActorHeap mShadowHeap; // D74
    Shadow* mNeckShadows[6]; // D78
    Shadow* mFaceShadow; // D90
    Timer mLandTimer; // D94
    u16 mEruptAnimFrames; // DA0
    u8 unkDA2[0x2];
    Timer mFireOutTimer; // DA4
    bool mIsFireOut; // DB0
    u8 unkDB1[0x3];
};
