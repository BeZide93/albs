#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/EnemyMediumAnim.hpp"
#include "Actor/Boss/EnemyMediumBossEvent.hpp"
#include "Actor/Boss/EnemyMediumCameraDelegate.hpp"
#include "Actor/Boss/EnemyMediumJointCallback.hpp"
#include "Actor/Boss/EnemyMediumState.hpp"
#include "Actor/Boss/MediumStunPhase.hpp"
#include "Actor/Boss/WallRingRay.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CameraEvent;
class CameraParam;
class EnemyDamage;
class EnemyMediumStick;
class Event;
class HitAttr;
class HitChecker;
class ModelTexture;
class WallTracer;

// Yuga, called Medium by the game: alone, or in the castle with two clones; mArgs[1] is 0 alone, 1 for the main one and 2 and 3 for the clones.
// 0xfc8 bytes
class EnemyMedium : public EnemyBase
{
public:
    SEAD_RTTI_OVERRIDE(EnemyMedium, EnemyBase);
    EnemyMedium(ActorParam* param); // 0016169C
    ~EnemyMedium(); // 00162D9C
    virtual void init(); // 0015ADD4 v14
    virtual void calc(); // 001608B0 v1C
    virtual void postCalc(s32 result); // 0015B77C v20
    virtual void onEventCalc(Event* event); // 0015D690 v28
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00160534 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001601EC v60
    EnemyMedium* getClone(s32 index); // 0015B580
    bool isMainAngry(); // 0015C534
    void updateInWall(); // 0015D6F4
    void findOthers(); // 0015F8F4
    EnemyMedium* getMain(); // 00161178
    void enterStartEventEndWait(); // 0015BB14
    void executeStartEventEndWait(); // 0015F8C8
    void exitStartEventEndWait(s32 next); // 00160190
    void enterEndEventEndWait(); // 0015FC0C
    void executeEndEventEndWait(); // 0015E4FC
    void exitEndEventEndWait(s32 next); // 0015FBE0
    void enterStartWait(); // 0015E430
    void executeStartWait(); // 0015C500
    void exitStartWait(s32 next); // 0015E2C4
    void enterWait(); // 0015BB18
    void executeWait(); // 0016122C
    void exitWait(s32 next); // 0015BAA4
    void enterChantToWall(); // 0015D0D4
    void executeChantToWall(); // 004F8938
    void exitChantToWall(s32 next); // 0015E54C
    void enterToWall(); // 0015C774
    void executeToWall(); // 0015AF20
    void exitToWall(s32 next); // 0015C66C
    void enterWallIn(); // 0015C900
    void executeWallIn(); // 0015B4F4
    void exitWallIn(s32 next); // 0015C680
    void enterWallWait(); // 0015D414
    void executeWallWait(); // 0015C114
    void exitWallWait(s32 next); // 0015D1E8
    void enterWallWaitForWallMove(); // 0016042C
    void executeWallWaitForWallMove(); // 0015FC8C
    void exitWallWaitForWallMove(s32 next); // 001603DC
    void enterWallWaitForWallOut(); // 0015D410
    void executeWallWaitForWallOut(); // 0015FB24
    void exitWallWaitForWallOut(s32 next); // 00160348
    void enterWallMove(); // 0015D270
    void executeWallMove(); // 0015BD40
    void exitWallMove(s32 next); // 0015D12C
    void enterWallOut(); // 0015CECC
    void executeWallOut(); // 0015B8C8
    void exitWallOut(s32 next); // 0015CE94
    void enterChantFireMagic(); // 0015FAFC
    void executeChantFireMagic(); // 0015E4BC
    void exitChantFireMagic(s32 next); // 0015FAF8
    void enterFireMagic(); // 0015CB98
    void executeFireMagic(); // 0015C314
    void exitFireMagic(s32 next); // 0015E2C0
    void enterChantThunderMagic(); // 001601C4
    void executeChantThunderMagic(); // 0015F888
    void exitChantThunderMagic(s32 next); // 0016018C
    void enterThunderMagic(); // 0015F42C
    void executeThunderMagic(); // 0015D5B0
    void exitThunderMagic(s32 next); // 0015EED8
    void enterChantSoldierMagic(); // 0016019C
    void executeChantSoldierMagic(); // 0015F848
    void exitChantSoldierMagic(s32 next); // 00160188
    void enterSoldierMagic(); // 0015EF88
    void executeSoldierMagic(); // 0015D4DC
    void exitSoldierMagic(s32 next); // 0015EED4
    void enterFlinch(); // 0015C6A8
    void executeFlinch(); // 0015AE04
    void exitFlinch(s32 next); // 0015C5C0
    void enterFlinchRevival(); // 004FAD44
    void executeFlinchRevival(); // 0015E2F0
    void exitFlinchRevival(s32 next); // 004FC554
    void enterReaction(); // 0015D26C
    void executeReaction(); // 0015BBF0
    void exitReaction(s32 next); // 0015D128
    void enterDie(); // 0015B884
    void executeDie(); // 00161168
    void exitDie(s32 next); // 0015B880
    void enterHide(); // 0015BAB0
    void executeHide(); // 00161228
    void exitHide(s32 next); // 0015BA5C
    void enterDummy(); // 0015C474
    void executeDummy(); // 0015ACFC
    void exitDummy(s32 next); // 0015C2D8
    void enterGuard(); // 0015C4B0
    void executeGuard(); // 0015AD00
    void exitGuard(s32 next); // 0015C2DC
    void enterPrepareAngry(); // 0015EEDC
    void executePrepareAngry(); // 0015D4A4
    void exitPrepareAngry(s32 next); // 0015EEBC
    void enterAngryWait(); // 0015E388
    void executeAngryWait(); // 0036BE4C
    void exitAngryWait(s32 next); // 0015EE94
    void enterAngry(); // 0015C420
    void executeAngry(); // 0015ABE8
    void exitAngry(s32 next); // 0015C2B8
    void enterAngryEnd(); // 0015D238
    void executeAngryEnd(); // 0015BA14
    void exitAngryEnd(s32 next); // 0015D104
    void enterEventHide(); // 0015E3CC
    void executeEventHide(); // 0015C2B4
    void exitEventHide(s32 next); // 0015E278
    void playAnimAt(EnemyMediumAnim anim, s32 blendFrames, f32 frame); // 0015AD54
    bool isMagicActive(); // 0015B650
    void disableContact(); // 0015D0E0
    void enableContact(); // 0015EE98
    void createFlat(); // 0015E550
    void changeCloneStates(EnemyMediumState state); // 00160430
    bool tryEscape(); // 00160484
    bool areClonesInState(EnemyMediumState state); // 0015FB88
    bool startWallMove(bool isForced); // 0015FF78
    void summonSoldier(sead::Vector3f* position, s32 angle); // 0015FA90
    bool isInFrontOfWall(sead::Vector3f* position); // 00521F10
    void updateAngryCamera(CameraParam* param, sead::Vector3f* at); // 0015CE4C
    void spawnFire(); // 0015CBD8

    StateMachine<EnemyMedium> mStateMachine; // 8BC
    Timer mStateTimer; // 8E0
    Timer mAttackWaitTimer; // 8EC
    Timer mRiseTimer; // 8F8
    s32 mTargetWall; // 904
    bool mIsNeighborWall; // 908
    u8 unk909[0x3];
    s32 mIntoWallAngle; // 90C
    f32 mWallSpeed; // 910
    s32 mMoveTargetWall; // 914
    bool mAttacksNext; // 918
    u8 unk919; // 919
    bool mIsFireForward; // 91A
    u8 unk91B[0x1];
    HitAttr* mStunHitAttr; // 91C
    HitAttr* mTrioHitAttr; // 920
    HitAttr* mNormalHitAttr; // 924
    HitAttr* mBarrierHitAttr; // 928
    Timer mStunPhaseTimer; // 92C
    Timer mFireTimer; // 938
    Timer mThunderTimer; // 944
    Timer mSummonTimer; // 950
    s32 mWallStuckFrames; // 95C
    EnemyMediumStick* mStick; // 960
    Animator* mSideAnimator; // 964
    Animator* mSideLineAnimator; // 968
    Animator* mFrontAnimator; // 96C
    Animator* mFrontLineAnimator; // 970
    ActorModel* mSideModel; // 974
    ActorModel* mFrontModel; // 978
    ModelTexture* mFlatTexture; // 97C
    ActorModel* mWallModel; // 980
    WallTracer* mWallTracer; // 984
    sead::Vector3f mWallPosition; // 988
    sead::Vector3f mWallTarget; // 994
    sead::Vector3f mPrevWallTarget; // 9A0
    bool mIsOnWall; // 9AC
    bool mIsFlatVisible; // 9AD
    bool mIsInWall; // 9AE
    u8 unk9AF[0x1];
    f32 mWallSpeedRate; // 9B0
    WallRing mWallRing; // 9B4
    s32 mParentPlacementActorId; // DD8
    ActorHeap mFlatHeap; // DDC
    ActorHeap mTracerHeap; // DE0
    ActorHeap mStateHeap; // DE4
    ActorHeap mAnimHeap; // DE8
    bool mStartsWithEvent; // DEC
    u8 unkDED[0x1];
    s16 mStunStartLife; // DEE
    bool mCanLeaveEntryWall; // DF0
    bool mIsPassChecked; // DF1
    u8 unkDF2[0x2];
    s32 mClonePlacementIds[2]; // DF4
    s32 mMainPlacementId; // DFC
    s32 mHeadJoint; // E00
    s32 mEntryWall; // E04
    s32 mExitWall; // E08
    s32 mWallMoveNum; // E0C
    xlink::HandleELink mAfterImageEffect; // E10
    HitChecker* mBarrier; // E18
    bool mSummonsFirst; // E1C
    u8 unkE1D[0x3];
    Timer mGuardTimer; // E20
    bool mIsAngry; // E2C
    u8 unkE2D[0x3];
    CameraEvent* mCameraEvent; // E30
    sead::Vector3f mVanishPosition; // E34
    Timer mVanishTimer; // E40
    u8 unkE4C[0x1];
    bool mRequestsEndDemo; // E4D
    bool mIsStunned; // E4E
    u8 unkE4F[0x1];
    xlink::HandleELink mStunEffect; // E50
    s32 mFloatPhase; // E58
    Animator* mAngryAnimator; // E5C
    EnemyMediumBossEvent mAngryEvent; // E60
    sead::Vector3f mAngryCameraAt; // F68
    sead::Vector3f mAngryCameraStartAt; // F74
    EnemyMediumCameraDelegate mAngryCameraDelegate; // F80
    s32 mAngryCameraStartAngle; // F90
    s32 mAngryCameraAngleOffset; // F94
    s32 mVanishedClone; // F98
    u8 unkF9C; // F9C
    MediumStunPhase mStunPhase; // F9D
    u8 unkF9E[0x2];
    f32 mStartAnimFrame; // FA0
    f32 mTargetTiltBackRate; // FA4
    EnemyMediumJointCallback mHeadCallback; // FA8
    s32 mTargetHeadAngle; // FB8
    sead::Vector3f mWallEntryPosition; // FBC
};
