#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Boss/EnemyJewelRockBossEvent.hpp"
#include "Actor/Boss/EnemyJewelRockDelegate.hpp"
#include "Actor/Boss/EnemyJewelRockJointCallback.hpp"
#include "Actor/Boss/EnemyJewelRockModelDelegate.hpp"
#include "Actor/Boss/EnemyJewelRockState.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/DampedSwing.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class EnemyJewelRockMask;
class EnemySubModel;
class HitInfo;

// A dark beast in jeweled armor that only the light of the candles makes vulnerable: first its limbs, then its mask, then the bare head.
// 0xc9c bytes
class EnemyJewelRock : public EnemyBase
{
public:
    SEAD_RTTI_OVERRIDE(EnemyJewelRock, EnemyBase);
    EnemyJewelRock(ActorParam* param); // 0026AB80
    ~EnemyJewelRock(); // 0026C01C
    virtual void calc(); // 002699E0 v1C
    virtual void postCalc(s32 result); // 00267404 v20
    virtual f32 getDamageRate(HitInfo* hit); // 002681EC v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00269640 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002695BC v60
    void updateJointAngles(); // 00266FF8
    void dropRupees(sead::Vector3f* position, s32 part, bool dropsFew); // 00267250
    s32 reflect(s32 attackKind, bool isThrown); // 00267F94
    void updateShapeSizes(); // 00268AE4
    void updateDarkEffects(); // 00268E70
    void damagePart(s32 part, s32 damage, s32 attackKind, bool dropsFew); // 00269288
    void getHitPosition(sead::Vector3f* out, s32* attackerId, s32 attackKind, sead::Vector3f* hitPosition); // 0053A440
    sead::Vector3f* getPartPosition(sead::Vector3f* out, s32 part); // 0053A4CC
    sead::Vector3f* rotateOffset(sead::Vector3f* out, sead::Vector3f* offset); // 0053A554
    bool isNearHead(sead::Vector3f* position); // 0053A720
    s32 findNearestPart(sead::Vector3f* position); // 0053A7AC
    bool isLit(); // 0053A900
    void enterWait(); // 00267B50
    void executeWait(); // 0026A8CC
    void enterTurn(); // 00267AEC
    void executeTurn(); // 0026A814
    void enterRun(); // 002675C8
    void executeRun(); // 00269F0C
    void exitRun(s32 next); // 00267498
    void enterSight(); // 002681DC
    void executeSight(); // 00266D28
    void enterTailSt(); // 00268730
    void executeTailSt(); // 00266E64
    void exitTailSt(s32 next); // 002685C0
    void enterTail(); // 00267ADC
    void executeTail(); // 0026A7BC
    void enterPreBark(); // 00268960
    void executePreBark(); // 00267608
    void enterBark(); // 00267968
    void executeBark(); // 0026A1F8
    void exitBark(s32 next); // 002678CC
    void enterBite(); // 002679BC
    void executeBite(); // 0026A284
    void exitBite(s32 next); // 002678DC
    void enterSuffer(); // 0026861C
    void executeSuffer(); // 00266D70
    void exitSuffer(s32 next); // 002685BC
    void enterBreak(); // 00268110
    void executeBreak(); // 00266858
    void exitBreak(s32 next); // 0026807C
    void enterShiftSt(); // 002689D4
    void executeShiftSt(); // 002676F8
    void exitShiftSt(s32 next); // 0026895C
    void enterShift(); // 0026816C
    void executeShift(); // 00266C68
    void exitShift(s32 next); // 0026810C
    void enterShiftEd(); // 00268970
    void executeShiftEd(); // 00267644
    void exitShiftEd(s32 next); // 002688B8
    void enterWeaken(); // 00268740
    void executeWeaken(); // 00266F10
    void exitWeaken(s32 next); // 002685C4
    void enterHide(); // 00267A24
    void executeHide(); // 0026A4D8
    void exitHide(s32 next); // 00267910
    void enterInterval(); // 00269008
    void executeInterval(); // 00267B88
    void enterFall(); // 002679E4
    void executeFall(); // 0026A468
    void exitFall(s32 next); // 002678FC
    void enterLand(); // 00267AB4
    void executeLand(); // 0026A780
    void exitLand(s32 next); // 00267914
    void enterReaction(); // 0026900C
    void executeReaction(); // 00267BAC
    void enterDie(); // 002674B4
    void executeDie(); // 00269E40
    void putOutCandles(bool all); // 002694A4
    void startDie(); // 002699B4
    bool onMoveContact(ContactInfo* contact); // 00268F94
    void onHitContact(ContactInfo* contact); // 00269010
    void filterHitContact(ContactInfo* contact); // 00269108
    void shrinkHeadJoints(); // 00269938
    void startMove(sead::Vector3f* position, EnemyJewelRockState state); // 00268830
    void chooseRunTarget(bool isStart); // 00267BD4
    void shootBullets(); // 002677A0
    void exitInterval(s32 next); // 004FCFC8

    ActorHeap mAnimHeap; // 8BC
    ActorHeap mMaskHeap; // 8C0
    ActorHeap mStateHeap; // 8C4
    StateMachine<EnemyJewelRock> mStateMachine; // 8C8
    EnemyJewelRockMask* mMasks[2]; // 8EC
    EnemySubModel* mBreakMask; // 8F4
    Timer mLitTimer; // 8F8
    bool mHasBarkedAtHalfLife; // 904
    u8 unk905[0x3];
    sead::Vector3f mCorners[4]; // 908
    sead::Vector3f mEdges[4]; // 938
    sead::Vector3f mCenter; // 968
    s32 mTargetAngle; // 974
    sead::Vector3f mRunStartPosition; // 978
    sead::Vector3f mTargetPosition; // 984
    f32 mMoveSpeed; // 990
    s32 mRunCount; // 994
    s32 mCornerIndex; // 998
    bool mRunsForward; // 99C
    bool mTurnsBack; // 99D
    bool mHasSkippedCorner; // 99E
    u8 unk99F[0x1];
    CollisionShape* mBiteShape; // 9A0
    Collider* mBiteAttack; // 9A4
    s32 mHitCount; // 9A8
    EnemyJewelRockBossEvent mEvent; // 9AC
    sead::Vector3f mCameraTarget; // AB4
    Timer mAppearTimer; // AC0
    s32 mShakeCount; // ACC
    bool mHasAppearStarted; // AD0
    u8 unkAD1[0x3];
    Timer mBreakTimer; // AD4
    Timer mBreakEndTimer; // AE0
    bool mIsSufferLooping; // AEC
    bool mIsMaskBroken; // AED
    u8 unkAEE[0x2];
    Timer mCandleTimer; // AF0
    Timer mShiftTimer; // AFC
    Timer mShiftEndTimer; // B08
    bool mHasDarkEffects; // B14
    u8 unkB15[0x3];
    EnemyJewelRockPart mJewelParts[5]; // B18
    sead::Vector3f mChestOffset; // B7C
    sead::Vector3f mRestShadowOffset; // B88
    s32 mLitCandleNum; // B94
    s32 mPrevLitCandleNum; // B98
    EnemyJewelRockState mNextState; // B9C
    s32 mHeadDamage; // BA0
    bool mIsHitEffective; // BA4
    bool mIsHurt; // BA5
    bool mIsMaskBreakStarted; // BA6
    bool mHasShifted; // BA7
    bool mIsLit; // BA8
    bool mWasLit; // BA9
    bool mCanWeaken; // BAA
    bool mHasWeakened; // BAB
    bool mHasShownWeaken; // BAC
    u8 unkBAD[0x3];
    xlink::HandleELink mDarkEffects[4]; // BB0
    EnemyJewelRockJointCallback mJointCallback; // BD0
    DampedSwings mSwings; // BF0
    EnemyJewelRockDelegate mHitContactFilter; // C5C
    EnemyJewelRockDelegate mHitContactDelegate; // C6C
    EnemyJewelRockDelegate mMoveContactDelegate; // C7C
    EnemyJewelRockModelDelegate mUpdateModelDelegate; // C8C
};
