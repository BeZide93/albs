#pragma once

#include "Actor/AreaChangeClip.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Player/DeadTimer.hpp"
#include "Actor/Player/PlayerAction.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class AreaChangeScene;
class BellEvent;
class CameraEvent;
class CatchInsectEvent;
class ColliderAttr;
class Event;
class GameOverEvent;
class GetDemoEvent;
class ObjPendantDelegate;
class PlayerColliders;
class PlayerInput;
class PlayerModel;
class PlayerMover;
class PlayerState;
class PullSwitchBase;
class RoomChangeEvent;
class WaitEvent;

// Holds the player's current state and goes from one to the next.
// 0x17c bytes
class PlayerStateMgr : public sead::IDisposer
{
public:
    PlayerStateMgr(PlayerObject* player); // 002933AC
    ~PlayerStateMgr(); // 00293774
    PlayerState* createStateRS(); // 006541A4
    PlayerState* createStateBow(); // 006541C0
    PlayerState* createStateGetDemo(); // 006541DC
    PlayerState* createStateDash(); // 006541F8
    PlayerState* createStateDemo(); // 00654214
    PlayerState* createStateDoor(); // 00654230
    PlayerState* createStateDie(); // 0065424C
    PlayerState* createStateCarry(); // 00654268
    PlayerState* createStateSwim(); // 00654284
    PlayerState* createStateTalk(); // 006542A0
    PlayerState* createStateSword(); // 006542BC
    PlayerState* createStateHammer(); // 006542D8
    PlayerState* createStateIceRod(); // 006542F4
    PlayerState* createStateMove(); // 00654310
    PlayerState* createStateShield(); // 0065432C
    PlayerState* createStateDamage(); // 00654348
    PlayerState* createStateFireRod(); // 00654364
    PlayerState* createStateSandRod(); // 00654380
    PlayerState* createStateTornade(); // 0065439C
    PlayerState* createStateHookShot(); // 006543B8
    PlayerState* createStatePushPull(); // 006543D4
    PlayerState* createStateBoomerang(); // 006543F0
    PlayerState* createStateItem(); // 0065440C
    PlayerState* createStatePreWall(); // 00654428
    PlayerState* createStateStageChange(); // 00654444
    bool applyStateChange(); // 002908B8
    bool isWalkingOnRail(); // 0028F1C8
    bool startGetDemo(GetItem item, s32 giverId, bool isRental, ObjPendantDelegate* onEnd); // 0029218C
    bool startPullSword(bool holdsSword); // 002923F8
    bool startWait(); // 00292510
    bool startCatchInsect(BottleContent content, s32 insectId); // 002925A8
    bool setDemoPosition(sead::Vector3f* position, s32 angle); // 002926DC
    bool startWarpSagesOut(StageLocation* location); // 002903E8
    void requestRoomChangeEvent(); // 00292530
    s32 getCameraTarget(sead::Vector3f* outPosition); // 0053F758
    bool startWinded(sead::Vector3f* velocity, bool isFallKept); // 00291A70
    void getShadowPosition(sead::Vector3f* outPosition); // 0028F968
    void updateModel(); // 0028FE4C
    void onEventCalc(Event* event); // 00290EA8
    void stopBlinking(); // 002914A0
    void update(PlayerColliders* colliders, bool isInEvent); // 002927A0
    bool isBlinkedOut(); // 0053F418
    bool isCutting(); // 0053F488
    bool isInEvent(); // 0053F4BC
    PlayerStateGroup getStateGroup(); // 0053F5E0
    PlayerStateGroup getPrevStateGroup(); // 0053F5F4
    bool canSearchWall(); // 0053F608
    bool isInvincible(); // 0053F7B0
    bool isNotFalling(); // 0053F7B8
    PlayerAnimId getIdleAnim(); // 0053F7CC
    s32 getNextState(); // 0053F98C
    bool isUsingHintGlasses(); // 0053F9C0
    bool showsFins(); // 0053F9C8
    bool showsShield(); // 0054000C
    bool canChangeItems(); // 00540048
    void* changeState(s32 state); // 0028F7B0
    void updateCanRingBell(); // 002904F8
    bool checkWallDamage(); // 0028FA44
    bool isInAir(); // 0053F72C
    bool showsBoomerang(); // 0053F768
    bool ignoresCollision(); // 0053F910
    bool canRunOutOfMagic(); // 0053F998
    bool isPressedToGround(); // 0053F6D8
    bool showsPaper(); // 00540230
    bool showsPackage(); // 0053F164
    bool canSetSafePoint(); // 0053FC7C
    bool canStandStill(); // 0053FF58
    void rememberStage(); // 00293388
    bool isReachingOut(); // 0053FD00
    bool followsGround(); // 00540084
    bool isWalking(); // 0053FB04
    void updateStage(); // 002914B0
    bool hasKandelaarOut(); // 0052E8B4
    bool startBell(s32 a1, s32 a2, s32 a3); // 00290470
    void setGettingSword(bool isOn); // 002919F0
    bool loseShield(); // 002918E0
    bool startResultState(s32 result); // 00291F60
    bool hasFairyLeft(); // 0053F098
    void prepareCourse(); // 0028F7C8
    bool walkToExit(RoomExit* exit, sead::Vector3f* direction, f32 distance); // 002923B8
    bool isHitDuringDash(s32 codes, ColliderAttr* attr); // 0053F4F8
    bool hasBodyCollider(); // 0054012C
    bool isGuarded(sead::Vector3f* attackDirection, sead::Vector3f* hitPosition, s32 codes, ColliderAttr* attr); // 0053F2D4
    bool startSwordRecoil(sead::Vector3f* position, bool spins, f32 speed); // 002917AC
    bool startSwordRecoil(bool spins, f32 speed); // 002917DC
    bool startSwordCompete(); // 00291918
    void setAreaChange(AreaChangeScene* area); // 00292184
    bool canLeave(bool isRoomChange); // 0053FD30
    bool showsFissure(); // 0053FEF0
    bool requestWallOut(bool isForced); // 0028FE08
    void onHookShotEnd(sead::Vector3f* tip, s32 material, s32 code); // 0028F270
    void moveByHookShot(sead::Vector3f* move); // 0028FBF8
    bool isUsingHookShot(); // 0053F938
    void startHookShotPull(PullSwitchBase* pullSwitch); // 00292064
    bool startRSWait(); // 002916D0
    s32 getHeldActorId(); // 0053F29C
    bool isPushing(); // 0053F268
    bool startDieRental(); // 002903C8
    void setHeldItemRaised(bool isRaised); // 0029029C
    bool startHammerJump(u8 isBig, s32 angle); // 00290784
    bool isLettingGoOfHookShot(); // 0053FA20
    bool isHookShotPullDone(); // 005401A0
    bool startWarpHoleOut(StageLocation* location, s32 warpHoleId); // 00291950
    void clearHeldItem(); // 002904EC
    void holdSword(); // 002919DC
    bool startWarpFloorOut(StageLocation* location, s32 warpFloorId); // 00291C30
    bool startHammerRecoil(f32 speed); // 00291A0C
    bool startHammerRecoil(sead::Vector3f* position, f32 speed); // 00291A40
    bool startNetRecoil(sead::Vector3f* position, f32 power); // 00291FE8
    bool startSwimFlowing(sead::Vector3f* velocity); // 002915C0
    bool isSwimming(); // 0053FB2C
    void startBroomRide(s32 mapleId); // 0028F220
    void startBroomTransferIn(s32 mapleId); // 0028FBD0
    void startBroomLand(); // 002D55C4
    bool isNotCrossingWorlds(); // 005401C8
    void startTalk(); // 0028F2F0
    void endTalk(); // 0028FC40
    void enterStage(); // 0028F370
    void startBlinking(u8 noBlinkFrames); // 00291CB4
    f32 getWalkSpeed(bool isMerged); // 002900EC
    bool canTakeOutShield(); // 0053F958
    void changeFlowAnim(PlayerAnimId anim, PlayerAnimId nextAnim); // 00291FCC
    void requestStageChange(); // 0029061C
    void setGrabMatrix(sead::Matrix34f* matrix); // 00291710
    bool grabByLikeLike(sead::Matrix34f* matrix, bool struggles, s32 damage); // 0028F824
    bool startEatingApple(bool isRed); // 002902CC
    bool hasDashedInto(s32* actorId); // 0053F1D4
    bool startSwordReplace(bool holdsSword); // 002924D8
    bool startWalkToTarget(sead::Vector3f* target, s32 angle); // 00292018
    bool hasReachedTarget(); // 0053FA50
    bool walkOnRail(u8 rail, u8 isReversed, f32 speed); // 00290248
    void setWallInSide(u8 side); // 0028F7C0
    bool forceOutOfWall(s32 damage); // 0029208C
    void clearBellStarted(); // 00290288
    bool startRingBell(); // 002915A0
    bool startBoyoyon(s32 angle, f32 speed); // 00291520
    bool lieDown(); // 0028F7EC
    bool isPullStarting(); // 0053F22C
    bool damageWithIce(s32 damage); // 00290328
    bool swimAtHeight(f32 height); // 00290824
    bool pullRaft(); // 0028F248
    bool isOnRaft(); // 0028F2B0
    void turnBack(); // 0028F92C
    bool belchByLikeLike(); // 0028FCD0
    bool startResurge(); // 0028FD08
    bool startLikeLikeChew(); // 002901D8
    bool startKinStaAbsorb(); // 00290210
    bool damageWithFire(bool isFromBehind, s32 damage, s32 angle, f32 speed); // 002906B8
    bool damageWithDizziness(s32 damage); // 00291814
    void keepItemOut(); // 00291CCC
    void setNextRoom(RoomExit* exit, sead::Vector3f* position); // 00291CF8
    bool damageWithElectricity(s32 damage); // 00291E28
    bool startDamageGrab(); // 00291EC0
    bool onPickupItemTouch(); // 00291F28
    bool damageWithPotion(s32 damage); // 002920E8
    bool startWaitAnim(); // 00292384
    bool startSkyward(); // 00292430
    bool endTelepathy(bool holdsSword); // 00292468
    bool startWaitTriForce(); // 002924A0
    bool startTelepathy(bool holdsSword); // 00292740
    bool isTurningBack(); // 0053FADC
    void getCarryOffset(sead::Vector3f* out); // 0053F534
    bool startItemGetB(); // 00292570
    s32 getStateAngle(); // 0053F408
    bool isGetDemoState(s32 state); // 0053FF0C
    bool keepsHeldButtons(); // 0053FF38
    bool canBeEaten(); // 005401E8

    PlayerObject* mPlayer; // 10
    PlayerInput* mInput; // 14
    PlayerModel* mModel; // 18
    PlayerMover* mMover; // 1C
    PlayerAction mAction; // 20
    s16 mPrevState; // 40
    s16 mState; // 42
    s32 mStateTimer; // 44
    PlayerState* mCurrentState; // 48
    PlayerStateArg mStateArg; // 4C
    DeadTimer mDeadTimer; // 54
    CameraEvent* mStateCameraEvent; // 60
    WaitEvent* mWaitEvent; // 64
    GameOverEvent* mGameOverEvent; // 68
    GetDemoEvent* mGetDemoEvent; // 6C
    RoomChangeEvent* mRoomChangeEvent; // 70
    BellEvent* mBellEvent; // 74
    CatchInsectEvent* mCatchInsectEvent; // 78
    bool mAreItemsDisabled; // 7C
    u8 unk7D[0x1];
    u8 mAreaChangeKind; // 7E
    u8 mBlinkFrames; // 7F
    u8 mNoBlinkFrames; // 80
    u8 unk81[0x3];
    s8 mHeldItem; // 84
    u8 unk85[0x3];
    s32 mWalkAngle; // 88
    f32 mWalkDistance; // 8C
    u8 unk90[0x8];
    PlayerModelEffect mModelEffect; // 98
    bool mIsRoomChangeWanted; // BC
    bool mIsGameOverWanted; // BD
    bool mIsCameraEventWanted; // BE
    bool mHasStartedBell; // BF
    bool mIsUsingHintGlasses; // C0
    bool mIsOnRaft; // C1
    bool mWasOnRaft; // C2
    bool mIsGettingSword; // C3
    bool mWasPeaceful; // C4
    bool mIsEatingApple; // C5
    bool mIsAppleRed; // C6
    bool mCanPlayIdleAnim; // C7
    bool mIsDestroying; // C8
    bool mIsSwordPutAway; // C9
    bool mHasFallenIntoLava; // CA
    bool mIsHeldItemLowered; // CB
    bool mIsDashWanted; // CC
    bool mCanSetSafePoint; // CD
    bool mCanRingBell; // CE
    bool mIsMoveBlocked; // CF
    bool mHasSafePoints; // D0
    u8 unkD1[0x3];
    AreaChangeScene* mAreaChange; // D4
    bool mHasNextRoom; // D8
    bool mIsNextRoomInStage; // D9
    u8 unkDA; // DA
    u8 unkDB; // DB
    RoomExit mNextRoom; // DC
    sead::Vector3f mNextRoomDirection; // 104
    f32 mNextRoomDistance; // 110
    bool mHasNextFloor; // 114
    bool mIsNextFloorInStage; // 115
    u8 unk116; // 116
    u8 unk117; // 117
    RoomExit mNextFloor; // 118
    sead::Vector3f mNextFloorDirection; // 140
    f32 mNextFloorDistance; // 14C
    u8 mWaitingItem; // 150
    u8 unk151[0x3];
    StageLocation mWarpLocation; // 154
    u8 mMiniGameItem; // 160
    u8 mWallInSide; // 161
    u8 unk162[0x2];
    StageLocation mPrevStage; // 164
    sead::Vector3f mTornadeCameraPosition; // 170
};
