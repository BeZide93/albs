#include "Actor/Player/DeadTimer.hpp"

#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateBoomerang.hpp"
#include "Actor/Player/PlayerStateBow.hpp"
#include "Actor/Player/PlayerStateCarry.hpp"
#include "Actor/Player/PlayerStateDamage.hpp"
#include "Actor/Player/PlayerStateDash.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Actor/Player/PlayerStateDie.hpp"
#include "Actor/Player/PlayerStateDoor.hpp"
#include "Actor/Player/PlayerStateFireRod.hpp"
#include "Actor/Player/PlayerStateGetDemo.hpp"
#include "Actor/Player/PlayerStateHammer.hpp"
#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Actor/Player/PlayerStateIceRod.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateItem.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStatePushPull.hpp"
#include "Actor/Player/PlayerStateRS.hpp"
#include "Actor/Player/PlayerStateSandRod.hpp"
#include "Actor/Player/PlayerStateShield.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/Player/PlayerStateSwim.hpp"
#include "Actor/Player/PlayerStateSword.hpp"
#include "Actor/Player/PlayerStateTalk.hpp"
#include "Actor/Player/PlayerStateTornade.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Event/BellEvent.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/CatchInsectEvent.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/GetDemoEvent.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/WaitEvent.hpp"
#include "Field/Course.hpp"
#include "Heap/Heap.hpp"
#include "Math/Spring.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006A33C0[];

PlayerStateMgr::PlayerStateMgr(PlayerObject* player)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap), mDeadTimer(player)
{
    f32 x;
    mPlayer = player;
    mInput = player->mInput;
    mModel = player->mModel;
    mMover = player->mMover;
    mAction.mActorId = 0;
    mAction.mInfo.mActorHandle = 0;
    mAction.mInfo.mItemId = 0;
    mAction.mInfo.mIndex = -1;
    mAction.reset();
    mPrevState = -1;
    mState = 0;
    mStateTimer = 0;
    mCurrentState = (PlayerState*)operator new(0x1CC, sead::Heap::getCurrent(), 4);
    mStateArg.mPlayer = player;
    mStateArg.mStateMgr = this;
    mStateCameraEvent = new CameraEvent("\203\112\203\201\203\211\203\103\203\170\203\223\203\147" /* カメライベント */, 0, 0, true);
    mWaitEvent = new WaitEvent(0, 0);
    mGameOverEvent = new GameOverEvent();
    mGetDemoEvent = new GetDemoEvent();
    mRoomChangeEvent = new RoomChangeEvent();
    mBellEvent = new BellEvent();
    mCatchInsectEvent = new CatchInsectEvent();
    mAreItemsDisabled = false;
    mAreaChangeKind = 0;
    mBlinkFrames = 0;
    mNoBlinkFrames = 0;
    mHeldItem = 0;
    mWalkAngle = 0;
    mWalkDistance = 0.0f;
    copy<2>((u8*)this + 0x90, (void*)data_006A33C0);
    mModelEffect.mStateMgr = this;
    new (&mModelEffect.mSpring) Spring();
    mModelEffect.mIsInvincible = false;
    mModelEffect.mSpring.mValue = 1.0f;
    mModelEffect.mSpring.mVelocity = 0.0f;
    mModelEffect.mSwordBeamWait = 0;
    mModelEffect.mFrames = 0;
    mModelEffect.mOffsetY = 0.0f;
    mModelEffect.mShadowRate = 0.5f;
    mModelEffect.mShadowRateGoal = 0.5f;
    mIsRoomChangeWanted = false;
    mIsGameOverWanted = false;
    mIsCameraEventWanted = false;
    mHasStartedBell = false;
    mIsUsingHintGlasses = false;
    mIsOnRaft = false;
    mWasOnRaft = false;
    mIsGettingSword = false;
    mWasPeaceful = true;
    mIsEatingApple = false;
    mIsAppleRed = true;
    mCanPlayIdleAnim = true;
    mIsDestroying = false;
    mIsSwordPutAway = false;
    mHasFallenIntoLava = false;
    mIsHeldItemLowered = false;
    mIsDashWanted = false;
    mCanSetSafePoint = true;
    mCanRingBell = false;
    mIsMoveBlocked = false;
    mHasSafePoints = true;
    mAreaChange = NULL;
    mNextRoom.mPosition.x = 0.0f;
    mNextRoom.mPosition.y = 0.0f;
    mNextRoom.mPosition.z = 0.0f;
    field<f32>(this, 0xE8) = 0.0f;
    field<f32>(this, 0xEC) = 0.0f;
    field<f32>(this, 0xF0) = 0.0f;
    mNextRoom.mAngle = 0;
    mNextRoom.unk1C = 0;
    mNextRoom.mRoom = -1;
    mNextRoom.unk20 = -1;
    mNextRoom.unk22 = -1;
    mNextRoom.unk24 = 0;
    mHasNextRoom = false;
    mIsNextRoomInStage = false;
    unkDB = 0;
    unkDA = 0;
    mNextRoomDistance = 0.0f;
    mNextFloor.mPosition.x = 0.0f;
    mNextFloor.mPosition.y = 0.0f;
    mNextFloor.mPosition.z = 0.0f;
    field<f32>(this, 0x124) = 0.0f;
    field<f32>(this, 0x128) = 0.0f;
    field<f32>(this, 0x12C) = 0.0f;
    mNextFloor.mAngle = 0;
    mNextFloor.unk1C = 0;
    mNextFloor.mRoom = -1;
    mNextFloor.unk20 = -1;
    mNextFloor.unk22 = -1;
    mNextFloor.unk24 = 0;
    mHasNextFloor = false;
    mIsNextFloorInStage = false;
    unk117 = 0;
    unk116 = 0;
    mNextFloorDistance = 0.0f;
    mWaitingItem = 0;
    mWarpLocation.mCourse = cCourse_FieldLight;
    mWarpLocation.mStage = 0;
    mWarpLocation.mEntrance = 0;
    mWarpLocation.mHasEntrance = false;
    mMiniGameItem = 8;
    mWallInSide = 0;
    mPrevStage.mCourse = cCourse_FieldLight;
    mPrevStage.mStage = 0;
    mPrevStage.mEntrance = 0;
    mPrevStage.mHasEntrance = false;
    mTornadeCameraPosition.x = 0.0f;
    mTornadeCameraPosition.y = 0.0f;
    mTornadeCameraPosition.z = 0.0f;
    mModel->mUpperAnim.mStateMgr = this;
    mModel->mLowerAnim.mStateMgr = this;
    mIsRoomChangeWanted = true;
    u8* creator = &sPlayerStateCreators[sPlayerStateInfos[mState].mGroup * 8];
    s32 creatorAdjust = field<s32>(creator, 0x4);
    s32 creatorOwner = (s32)((u8*)this + (creatorAdjust >> 1));
    ((void (*)(s32))((creatorAdjust & 1) == 0 ? field<s32>(creator, 0x0) : field<s32>(field<s32>(creatorOwner, 0x0), field<s32>(creator, 0x0))))(creatorOwner);
}

PlayerStateMgr::~PlayerStateMgr()
{
    mIsDestroying = true;
    PlayerState* currentState = mCurrentState;
    currentState->~PlayerState();
}

DeadTimer::DeadTimer(PlayerObject* player)
{
    field<s32>(this, 0x0) = (s32)player;
    mPlayer = player;
    mFrames = 0;
}

// The functions that make a state return it. There always is room for one: without, the game leaves this object in the register.
PlayerState* PlayerStateMgr::createStateRS()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateRS(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateBow()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateBow(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateGetDemo()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateGetDemo(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateDash()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateDash(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateDemo()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateDemo(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateDoor()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateDoor(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateDie()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateDie(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateCarry()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateCarry(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateSwim()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateSwim(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateTalk()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateTalk(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateSword()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateSword(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateHammer()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateHammer(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateIceRod()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateIceRod(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateMove()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateMove(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateShield()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateShield(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateDamage()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateDamage(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateFireRod()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateFireRod(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateSandRod()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateSandRod(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateTornade()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateTornade(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateHookShot()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateHookShot(&mStateArg);
}

PlayerState* PlayerStateMgr::createStatePushPull()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStatePushPull(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateBoomerang()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateBoomerang(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateItem()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateItem(&mStateArg);
}

PlayerState* PlayerStateMgr::createStatePreWall()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStatePreWall(&mStateArg);
}

PlayerState* PlayerStateMgr::createStateStageChange()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return (PlayerState*)this;
    return new (currentState) PlayerStateStageChange(&mStateArg);
}
