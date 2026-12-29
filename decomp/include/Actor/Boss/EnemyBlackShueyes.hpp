#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/BlackShueyesBallEffect.hpp"
#include "Actor/Boss/BlackShueyesBallGroup.hpp"
#include "Actor/Boss/EnemyBlackShueyesBossEvent.hpp"
#include "Actor/Boss/EnemyBlackShueyesDelegate.hpp"
#include "Actor/Boss/EnemyBlackShueyesEmptyDelegate.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CameraEvent;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class Event;
class HitAttr;
class HitInfo;
class Rail;
class Shadow;

// The boss of the Ice Ruins: a big eye in a block of ice, which fire melts, with three balls that circle around it, and three more below 0x60 life.
// 0xca0 bytes, as far as is known
class EnemyBlackShueyes : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_AppearCreateBox = 2,
        cState_AppearCreateBall = 3,
        cState_AppearWait = 4,
        cState_Wait = 5,
        cState_Move = 6,
        cState_BodyAttackSt = 7,
        cState_BodyAttack = 8,
        cState_BodyAttackEd = 9,
        cState_AttackSt = 10,
        cState_Attack = 11,
        cState_AttackEd = 12,
        cState_Fall = 13,
        cState_Escape = 14,
        cState_FireEscape = 15,
        cState_RecoverMove = 16,
        cState_RecoverIce = 17,
        cState_RecoverCreate = 18,
        cState_Reaction = 19,
        cState_Die = 20,
    };

    SEAD_RTTI_OVERRIDE(EnemyBlackShueyes, EnemyBase);
    EnemyBlackShueyes(ActorParam* param); // 0032DB20
    ~EnemyBlackShueyes(); // 0032EC88
    virtual void calc(); // 0032D154 v1C
    virtual void postCalc(s32 result); // 00328FA0 v20
    virtual void onEventCalc(Event* event); // 0032B7E4 v28
    virtual f32 getDamageRate(HitInfo* hit); // 0032A440 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0032C544 v5C
    void updateBoxModel(); // 00329078
    void updateBoxShape(); // 0032A0A8
    void updateBoxShadow(); // 0032A210
    void updateShadowOffset(); // 0032BD84
    void enterHide(); // 00329BE8
    void executeHide(); // 0032D848
    void enterAppear(); // 0032A7E8
    void executeAppear(); // 00328A88
    void enterAppearCreateBox(); // 0032C42C
    void executeAppearCreateBox(); // 0032BE20
    void enterAppearCreateBall(); // 0032C514
    void executeAppearCreateBall(); // 0032C0AC
    void enterAppearWait(); // 0032B9E0
    void executeAppearWait(); // 0036BDF4
    void enterWait(); // 00329F74
    void executeWait(); // 0032DABC
    void enterMove(); // 00329C70
    void executeMove(); // 0032D874
    void enterBodyAttackSt(); // 0032C384
    void executeBodyAttackSt(); // 0032B5B0
    void exitBodyAttackSt(s32 nextState); // 0032C174
    void enterBodyAttack(); // 0032B9F4
    void executeBodyAttack(); // 0032A498
    void exitBodyAttack(s32 nextState); // 0036E418
    void enterBodyAttackEd(); // 0032C1EC
    void executeBodyAttackEd(); // 0032B23C
    void exitBodyAttackEd(s32 nextState); // 0032C108
    void enterAttackSt(); // 0032B6D8
    void executeAttackSt(); // 00329940
    void exitAttackSt(s32 nextState); // 0032C7CC
    void enterAttack(); // 0032A8E8
    void executeAttack(); // 00328B20
    void exitAttack(s32 nextState); // 0032A52C
    void enterAttackEd(); // 0032B6CC
    void executeAttackEd(); // 003298E4
    void enterFall(); // 003299A4
    void executeFall(); // 0032D6FC
    void exitFall(s32 nextState); // 00329994
    void enterEscape(); // 0032A918
    void executeEscape(); // 00328BA4
    void enterFireEscape(); // 0032BA20
    void executeFireEscape(); // 0032A590
    void enterRecoverMove(); // 0032BE50
    void executeRecoverMove(); // 0032AC00
    void enterRecoverIce(); // 0032BCF8
    void executeRecoverIce(); // 0032AA44
    void enterRecoverCreate(); // 0032C408
    void executeRecoverCreate(); // 0032B90C
    void exitRecoverCreate(s32 nextState); // 0032C3DC
    void enterReaction(); // 0032B7D8
    void executeReaction(); // 00329FB4
    void enterDie(); // 00328FFC
    void executeDie(); // 0032D554
    void createBalls(); // 00328984
    void setBallEffect(bool isMain, BlackShueyesBallEffect kind); // 00328E30
    void setBallId(s32* id, s32 ball); // 00328FC8
    bool onBoxHit(ContactInfo* contact); // 003292DC
    void warpBalls(bool isMain, bool isShrinking); // 0032A2C0
    void returnBalls(bool isMain); // 0032AA6C
    void onBallReturn(s32 ball); // 0032ABD0
    bool findEscapePoint(); // 0032AD60
    bool updateRecoverIce(); // 0032AFC8
    void onDie(); // 0032C6D0
    bool onBodyContact(ContactInfo* contact); // 0032C6E8
    void getBallPosition(sead::Vector3f* outPosition, s32 ball); // 0032C72C
    bool onAttackContact(ContactInfo* contact); // 0032D634
    bool onPush(ContactInfo* contact); // 0032D678
    void flashTriangle(bool isMain, s32 frames, bool isAttack); // 0032C004

    ActorHeap mTriangleHeap; // 8BC
    ActorHeap mAnimHeap; // 8C0
    BlackShueyesBallGroup mMainBalls; // 8C4
    BlackShueyesBallGroup mSubBalls; // 99C
    s32 mBrakeTimer; // A74
    s32 mBrakeStart; // A78
    s32 mBrakeStep; // A7C
    ActorModel* mShadowModel; // A80
    Shadow* mBoxShadow; // A84
    ActorModel* mBoxModel; // A88
    CollisionShape* mBoxShape; // A8C
    HitAttr* mBoxHitAttr; // A90
    Rail* mMoveRail; // A94
    Rail* mEscapeRail; // A98
    CameraEvent* mCameraEvent; // A9C
    EnemyBlackShueyesBossEvent mBossEvent; // AA0
    StateMachine<EnemyBlackShueyes> mStateMachine; // BA8
    EnemyBlackShueyesDelegate mPushDelegate; // BCC
    EnemyBlackShueyesDelegate mOwnAttackDelegate; // BDC
    EnemyBlackShueyesDelegate mBoxHitDelegate; // BEC
    EnemyBlackShueyesDelegate mBodyDelegate; // BFC
    EnemyBlackShueyesEmptyDelegate mEmptyDelegate; // C0C
    xlink::HandleELink mMeltEffect; // C1C
    sead::Vector3f mTargetPosition; // C24
    sead::Vector3f mAttackTarget; // C30
    s32 mSpinSpeed; // C3C
    s32 mTargetAngle; // C40
    f32 mBoxRadius; // C44
    f32 mSpeed; // C48
    u8 unkC4C[0x4];
    f32 mBodyScale; // C50
    f32 mBoxShadowScale; // C54
    s32 mRailPoint; // C58
    s32 mPrevRailPoint; // C5C
    s32 mTimer; // C60
    s32 mJumpCount; // C64
    s32 mRecoverLife; // C68
    s32 mMoveCount; // C6C
    s32 mGoalPoint; // C70
    s32 mShotCount; // C74
    s32 mPulseLife; // C78
    s32 mFastPulseLife; // C7C
    s32 mBounceTimer; // C80
    s32 mIdleAnim; // C84
    s32 mRootJoint; // C88
    s32 mFireInvincibleTimer; // C8C
    u8 mStep; // C90
    u8 unkC91[0x2];
    bool mTiltsWithGround; // C93
    bool mHasShownRecoverEvent; // C94
    bool mIsMelting; // C95
    bool mIsSecondPhase; // C96
    bool mIsTriangleAttackNext; // C97
    bool mIsBounceBig; // C98
    bool mIsTransforming; // C99
    bool mIsSpinInterrupted; // C9A
    bool mIsDamageAnimB; // C9B
    bool mIsModelUpdated; // C9C
    u8 unkC9D[0x3];
};
