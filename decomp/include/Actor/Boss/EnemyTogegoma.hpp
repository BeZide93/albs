#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyTogegomaBossEvent.hpp"
#include "Actor/Boss/EnemyTogegomaDelegate.hpp"
#include "Actor/Boss/EnemyTogegomaState.hpp"
#include "Actor/Boss/EnemyTogegomaTouchDelegate.hpp"
#include "Actor/Boss/TogegomaPhase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitAttr;
class HitInfo;
class Shadow;

// A spinning top whose eye is its weak point. When it has lost its life it lifts itself onto three disks, then onto five, that have to be knocked out from under it one by one.
// 0x758 bytes
class EnemyTogegoma : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_OpeningPre = 1,
        cState_OpeningMain = 2,
        cState_OpeningEnd = 3,
        cState_Ready = 4,
        cState_Move = 5,
        cState_Tornado = 6,
        cState_Stun = 7,
        cState_Spin = 8,
        cState_Ride = 9,
        cState_JumpSt = 10,
        cState_JumpEd = 11,
        cState_Damage = 12,
        cState_Freeze = 13,
        cState_Knockdown = 14,
        cState_Transform = 15,
        cState_Transformdown = 16,
        cState_Die = 17,
    };

    SEAD_RTTI_OVERRIDE(EnemyTogegoma, Actor);
    EnemyTogegoma(ActorParam* param); // 00228D18
    ~EnemyTogegoma(); // 00229990
    virtual void calc(); // 00227AD4 v1C
    virtual void postCalc(s32 result); // 00224658 v20
    bool damageDisk(s32 damage); // 00223FD0
    void executeDamage(); // 00224184
    void executeFreeze(); // 00224304
    void executeJumpEd(); // 002244C4
    void executeJumpSt(); // 0022454C
    void enterDie(); // 0022469C
    void createShadowModel(); // 002247BC
    void updateEye(); // 002249B0
    void updateShadow(); // 00224D78
    s32 getReadySpin(s32 delay, f32 speed); // 00224FB8
    void findJoints(); // 002251F4
    void executeKnockdown(); // 00225380
    void executeTransform(); // 002254CC
    void setDiskMatrix(s32 angle, s32 joint, bool isBottom, f32 offsetX, f32 offsetZ); // 002255D0
    void exitFreeze(s32 next); // 00225784
    void enterDamage(); // 00225818
    void enterFreeze(); // 00225A6C
    void enterJumpEd(); // 00225B74
    void enterJumpSt(); // 00225BAC
    void createAnimators(); // 00225E24
    void createCollision(); // 00225FDC
    bool takePotion(); // 00226880
    void updateAnims(); // 00226BBC
    void checkBodyHit(); // 00226D70
    bool onAttackHit(ContactInfo* contact); // 00227020
    void enterKnockdown(); // 002270E4
    void enterTransform(); // 0022713C
    void executeTransformdown(); // 0022721C
    void onTouch(s32* actorId, bool isTouching); // 002272E4
    void updateShapes(); // 00227374
    void setBright(bool isBright); // 00227500
    void updateHeight(); // 002275F4
    void enterTransformdown(); // 002276F4
    void updateModelMatrix(); // 00227894
    void updateHits(); // 00227CA4
    void setDiskMatrices(f32 offsetX, f32 offsetZ); // 00227EB0
    void executeDie(); // 00228098
    void updateDisks(); // 002283D4
    void enterWait(); // 00224D48
    void executeWait(); // 00228CDC
    void enterOpeningPre(); // 0022731C
    void executeOpeningPre(); // 00225DF4
    void enterOpeningMain(); // 00227590
    void executeOpeningMain(); // 00226A6C
    void enterOpeningEnd(); // 00227310
    void executeOpeningEnd(); // 00225D18
    void enterReady(); // 00225324
    void executeReady(); // 00224068
    void exitReady(s32 next); // 002252F8
    void enterMove(); // 00224BF0
    void executeMove(); // 002287E4
    void exitMove(s32 next); // 00224BA4
    void enterTornado(); // 002269A8
    void executeTornado(); // 002246EC
    void exitTornado(s32 next); // 0022699C
    void enterStun(); // 00224D08
    void executeStun(); // 00228BBC
    void exitStun(s32 next); // 00224BE4
    void enterSpin(); // 00224CC8
    void executeSpin(); // 00228B50
    void enterRide(); // 00224C80
    void executeRide(); // 00228AE4
    void exitRide(s32 next); // 00224BD8
    void startDie(); // 0022787C
    bool onCoreHit(ContactInfo* contact); // 0022489C
    bool onBodyHit(ContactInfo* contact); // 00225014
    bool onContact(ContactInfo* contact); // 00228238
    bool checkCoreHit(); // 0022671C
    void takeDalian(); // 00227870
    void moveForward(); // 0022816C

    xlink::HandleELink mStunEffect; // 40C
    EnemyTogegomaDelegate mCoreHitDelegate; // 414
    EnemyTogegomaDelegate mBodyHitDelegate; // 424
    HitInfo* mHit; // 434
    EnemyTogegomaTouchDelegate mTouchDelegate; // 438
    EnemyTogegomaDelegate mCollideDelegate; // 448
    EnemyTogegomaDelegate mAttackDelegate; // 458
    StateMachine<EnemyTogegoma> mStateMachine; // 468
    EnemyTogegomaBossEvent mBossEvent; // 48C
    ActorModel* mModel; // 594
    CollisionShape* mBodyShape; // 598
    Collider mBodyAttack; // 59C
    f32 mBodyHalfHeight; // 600
    CollisionBody* mRideBody; // 604
    CollisionShape* mCoreShape; // 608
    CollisionShape* mCoreWallShape; // 60C
    CollisionBody* mCoreWallBody; // 610
    CollisionShape* mMoveWallShape; // 614
    CollisionBody* mMoveWallBody; // 618
    f32 mCoreHeight; // 61C
    CollisionShape* mTopShape; // 620
    Collider mTopAttack; // 624
    HitAttr* mTopHitAttr; // 688
    Animator* mAnimator; // 68C
    Animator* mEyeAnimator; // 690
    Animator* mMaterialAnimator; // 694
    Shadow* mShadow; // 698
    ActorModel* mShadowModel; // 69C
    f32 mShadowScale; // 6A0
    s32 mMoveAngle; // 6A4
    s32 mReflectAngle; // 6A8
    s32 mEyeAngle; // 6AC
    s32 mDown01Angle; // 6B0
    s32 mBody01Angle; // 6B4
    s32 mDown02Angle; // 6B8
    s32 mBody02Angle; // 6BC
    s32 mBody03Angle; // 6C0
    s32 mBody04Angle; // 6C4
    s32 mSwayAngle; // 6C8
    f32 mSwaySpeedRate; // 6CC
    s32 mKnockAngle; // 6D0
    s32 mLife; // 6D4
    s32 mEyeJoint; // 6D8
    s32 mDown01Joint; // 6DC
    s32 mBody01Joint; // 6E0
    s32 mDown02Joint; // 6E4
    s32 mBody02Joint; // 6E8
    s32 mBody03Joint; // 6EC
    s32 mBody04Joint; // 6F0
    EnemyTogegomaState mNextState; // 6F4
    f32 mSwaySize; // 6F8
    f32 mMaxSpeed; // 6FC
    f32 mSpeed; // 700
    sead::Vector3f mCameraTarget; // 704
    sead::Vector3f mJumpTarget; // 710
    Timer mFreezeTimer; // 71C
    s32 mShakeAngle; // 728
    f32 mShakeRate; // 72C
    sead::Vector3f mShakeOffset; // 730
    u8 mLowerDiskNum; // 73C
    TogegomaPhase mPhase; // 73D
    u16 mRideFrames; // 73E
    u16 mDiskDamage; // 740
    u16 mShakeDelay; // 742
    u8 mKnockTimer; // 744
    u8 mPlayerHitCooldown; // 745
    u8 mBounceTimer; // 746
    u8 mHitCooldown; // 747
    u8 mPotionDamage; // 748
    bool mIsReflecting; // 749
    bool mIsRidden; // 74A
    bool mIsBright; // 74B
    bool mIsEyeShut; // 74C
    bool mIsEyeOpening; // 74D
    bool mIsSwaying; // 74E
    bool mSpinsSlowly; // 74F
    bool mWasBodyHit; // 750
    bool mKeepsArrows; // 751
    bool mIsHitByDalian; // 752
    bool mPlaysMaterialAnim; // 753
    bool mHasMoveWall; // 754
    u8 unk755[0x3];
};
