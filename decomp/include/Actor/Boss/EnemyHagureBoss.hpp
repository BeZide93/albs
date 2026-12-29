#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/EnemyHagureBossDelegate.hpp"
#include "Actor/Boss/EnemyHagureBossEvent.hpp"
#include "Actor/Boss/EnemyHagureBossHitSide.hpp"
#include "Actor/Boss/EnemyHagureBossJointCallback.hpp"
#include "Actor/Boss/EnemyHagureBossTouchDelegate.hpp"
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
class Collider;
class CollisionBody;
class CollisionShapeCapsule;
class CollisionShapeOrientedBox;
class ContactInfo;
class EnemyDamage;
class GuardContact;
class HitAttr;
class HitInfo;
class Shadow;
class TransformTracker;

// Stalblind, the boss of Thieves' Hideout: a skeleton with a sword and a shield that is hard to see while it isn't attacking. mPhase goes up as it loses life: at 3 it throws its shield away, at 4 its head, which then flies on its own.
// 0xc08 bytes, as far as is known
class EnemyHagureBoss : public EnemyBase
{
public:
    enum State {
        cState_DosunWait = 0,
        cState_Move = 1,
        cState_Seek = 2,
        cState_Find = 3,
        cState_BackStep = 4,
        cState_Warp = 5,
        cState_WarpS = 6,
        cState_Attack = 7,
        cState_Attack2 = 8,
        cState_Attack3 = 9,
        cState_Attack4 = 10,
        cState_Attack5 = 11,
        cState_Attack6 = 12,
        cState_Blaze = 13,
        cState_OffShieldDemo = 14,
        cState_SeparationDemo = 15,
        cState_Reaction = 16,
    };

    SEAD_RTTI_OVERRIDE(EnemyHagureBoss, EnemyBase);
    EnemyHagureBoss(ActorParam* param); // 002A752C
    ~EnemyHagureBoss(); // 002A8B9C
    virtual void calc(); // 002A6084 v1C
    virtual void postCalc(s32 result); // 002A2A34 v20
    virtual f32 getDamageRate(HitInfo* hit); // 002A4678 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002A5C14 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002A5B90 v60
    void updateWeapons(); // 002A3D8C
    bool canBlock(); // 002A405C
    s32 getPhaseForLife(); // 002A40E8
    void updateShield(); // 002A4DF4
    void updateFires(); // 002A6890
    void enterDosunWait(); // 002A5350
    void executeDosunWait(); // 002A41AC
    void enterMove(); // 002A38B0
    void executeMove(); // 002A6C6C
    void enterSeek(); // 002A396C
    void executeSeek(); // 002A6F9C
    void enterFind(); // 002A3860
    void executeFind(); // 002A6B9C
    void enterBackStep(); // 002A4C7C
    void executeBackStep(); // 002A36C8
    void enterWarp(); // 002A39B4
    void executeWarp(); // 002A725C
    void enterWarpS(); // 002A45A8
    void executeWarpS(); // 002A25E4
    void enterAttack(); // 002A49BC
    void executeAttack(); // 002A28F0
    void enterAttack2(); // 002A4AAC
    void executeAttack2(); // 002A2AE4
    void enterAttack3(); // 002A4AE8
    void executeAttack3(); // 002A2C64
    void enterAttack4(); // 002A4B1C
    void executeAttack4(); // 002A2E6C
    void enterAttack5(); // 002A4B74
    void executeAttack5(); // 002A3238
    void enterAttack6(); // 002A4C00
    void executeAttack6(); // 002A33FC
    void enterBlaze(); // 002A452C
    void executeBlaze(); // 002A23B0
    void enterOffShieldDemo(); // 002A5A88
    void executeOffShieldDemo(); // 002A53B0
    void enterSeparationDemo(); // 002A5B08
    void executeSeparationDemo(); // 002A5870
    void enterReaction(); // 002A4D64
    void executeReaction(); // 002A3CD0
    void enterReactionWait(); // 002A5A78
    void executeReactionWait(); // 002A4DAC
    void enterDie(); // 002A354C
    void executeDie(); // 002A6768
    void startDie(); // 002A6000
    bool keepInArea(); // 002A22CC
    bool updateAlpha(bool isAppearing); // 002A27C4
    void moveForward(s32 angle); // 002A363C
    void startState(bool keepsHitCount); // 002A45FC
    bool isFacingPlayer(s32 margin, bool ignoresDistance); // 002A49F8
    void approachPlayer(bool onlyTurns); // 002A5DB4
    void enableContacts(); // 002A6014
    void disableContacts(); // 002A604C
    void endAttack(); // 002A6B54
    bool onSwordHit(ContactInfo* contact); // 002A52D8
    bool onShieldHit(ContactInfo* contact); // 002A57BC
    bool onBodyHit(ContactInfo* contact); // 002A56D0
    void onShieldTouch(s32* actorId); // 002A57B8
    void onSwordContact(ContactInfo* contact); // 002A6B90
    void onMoveContact(ContactInfo* contact); // 002A6B98

    EnemyHagureBossTouchDelegate mTouchDelegate; // 8BC
    ActorHeap mAnimHeap; // 8CC
    ActorHeap mMaterialAnimHeap; // 8D0
    EnemyHagureBossEvent mEvent; // 8D4
    GuardContact* mSwordContact; // 9DC
    StateMachine<EnemyHagureBoss> mStateMachine; // 9E0
    EnemyHagureBossJointCallback mJointCallback; // A04
    ActorModel* mShieldModel; // A10
    ActorModel* mSwordModel; // A14
    CollisionBody* mShieldBody; // A18
    Shadow* mShieldShadow; // A1C
    Shadow* mSwordShadow; // A20
    CollisionShapeCapsule* mSwordHitShape; // A24
    CollisionShapeOrientedBox* mShieldHitShape; // A28
    EnemyHagureBossDelegate mOwnCollisionDelegate; // A2C
    EnemyHagureBossDelegate* mSwordHitDelegate; // A3C
    EnemyHagureBossDelegate* mShieldHitDelegate; // A40
    EnemyHagureBossDelegate mOwnHitFilterDelegate; // A44
    sead::Vector3f mSwordTip; // A54
    sead::Vector3f mSwordBase; // A60
    sead::Vector3f mShieldPosition; // A6C
    sead::Vector3f mFrontPosition; // A78
    sead::Vector3f mCameraTarget; // A84
    sead::Vector3f mWarpTarget; // A90
    sead::Vector3f mWarpPoints[5]; // A9C
    u8 unkAD8[0xc];
    sead::Vector3f mSwordShadowPosition; // AE4
    CollisionShapeCapsule* mSwordShape; // AF0
    Collider* mSwordCollider; // AF4
    CollisionShapeOrientedBox* mShieldShape; // AF8
    Collider* mShieldCollider; // AFC
    sead::Vector3f mHeadPosition; // B00
    sead::Vector3f mShakeOffset; // B0C
    sead::Vector3f mEntryCameraTarget; // B18
    f32 mSpeed; // B24
    f32 mAlpha; // B28
    f32 mTargetAlpha; // B2C
    f32 mWeaponAlpha; // B30
    f32 mBodyShadowScale; // B34
    f32 mShakeAmplitude; // B38
    f32 mArmShakeAmplitude; // B3C
    s32 mRightWristJoint; // B40
    s32 mLeftWristJoint; // B44
    s32 mStartLife; // B48
    s32 mWarpRail; // B4C
    u16 mGuardFrames; // B50
    u8 unkB52[0x2];
    Timer mHitCounter; // B54
    Timer mStateTimer; // B60
    Timer mFireTimer; // B6C
    u8 mSeekStep; // B78
    u8 unkB79[0x3];
    s32 mMoveAngle; // B7C
    s32 mTurnSpeed; // B80
    s32 mSpinAngle; // B84
    s32 mShakePhase; // B88
    s32 mArmShakePhase; // B8C
    EnemyHagureBossHitSide mHitSide; // B90
    u8 mStep; // B91
    u8 mPhase; // B92
    u8 mAttack3Count; // B93
    bool mStateFlag; // B94
    bool mIsTurning; // B95
    bool mHasLostShield; // B96
    bool mHasLostHead; // B97
    bool mHasBlocked; // B98
    bool mWaitsForFlag; // B99
    bool mBreathesFire; // B9A
    bool mIsDefeated; // B9B
    bool mHasExploded; // B9C
    bool mSpinsNext; // B9D
    u8 unkB9E[0x2];
    TransformTracker* mShieldTracker; // BA0
    xlink::HandleELink mHardFires[5]; // BA4
    xlink::HandleELink mSoftFires[5]; // BCC
    HitAttr* mSwordHitAttr; // BF4
    EnemyHagureBossDelegate mSwordContactDelegate; // BF8
};
