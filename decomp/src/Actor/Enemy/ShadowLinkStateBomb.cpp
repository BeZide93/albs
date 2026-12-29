#include "Actor/Enemy/ShadowLinkStateBomb.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkMove.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjBombS.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateBomb::init()
{
    ShadowLinkState::init();
}

void ShadowLinkStateBomb::onDanger()
{
    if ((!isState(0) && !isState(2) && !isState(1)) || mStateMachine.mTimer < 0xA) return;
    changeState(5, 1);
}

void ShadowLinkStateBomb::executePutUp()
{
    AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        changeState(1, 1);
    }
}

bool ShadowLinkStateBomb::changeState(s8 state, s32 isForced)
{
    bool canChange = canChangeState(state, isForced);
    if (canChange) {
        s8 oldState = mStateMachine.mState;
        if (oldState != -1) {
            StateMachine<ShadowLinkStateBomb>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, oldState * 8) == 0) {
                s32 exitAdjust = field<s32>(exit, oldState * 8 + 0x4);
                if ((exitAdjust & 1) == 0 || exitAdjust == 0) goto L24;
            }
            (mStateMachine.mOwner->*exit[oldState])(state);
        }
    L24:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 prevState = (u8)mStateMachine.mState;
        mStateMachine.mState = state;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = prevState;
        if (events) {
            s8 newState = mStateMachine.mState;
            const char* stateName = ((u32)field<s32>(this, 0x74) <= (u32)newState ? (sead::SafeString*)field<s32>(this, 0x78) : (sead::SafeString*)(field<s32>(this, 0x78) + newState * 0x24))->cstr();
            mStateMachine.mEvents->start(stateName);
        }
        s8 enterState = mStateMachine.mState;
        StateMachine<ShadowLinkStateBomb>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, enterState * 8) == 0) {
            s32 enterAdjust = field<s32>(enter, enterState * 8 + 0x4);
            if ((enterAdjust & 1) == 0 || enterAdjust == 0) goto L55;
        }
        (mStateMachine.mOwner->*enter[enterState])();
    L55:;
        canChange = true;
    }
    return canChange;
}

void ShadowLinkStateBomb::executeAttack()
{
    EnemyShadowLink* owner = mOwner;
    AnimTrack* tracks = owner->mLinkModel.mUpperAnimator->mTracks;
    f32 frame = tracks->mFrame;
    f32 prevFrame = tracks->mPrevFrame;
    f32 endFrame = tracks->mEndFrame;
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((!(2.0f > prevFrame) || !(2.0f <= endFrame)) && !(2.0f <= frame)) goto L29;
        } else if (!(2.0f <= frame)) {
            goto L29;
        }
    } else if (!(prevFrame < 2.0f) || !(frame >= 2.0f)) {
        goto L29;
    }
    throwBomb();
    return;
L29:;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != endFrame) {
            return;
        }
        ShadowLinkStateMgr* stateMgr = owner->mStateMgr;
        if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) stateMgr->mCurrentState->returnToWait(1, 1);
    }
}

void ShadowLinkStateBomb::executeSearch()
{
    sead::Vector3f toBomb;
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(mBombId);
    ObjBombS* bomb = sead::DynamicCast<ObjBombS>(actor);
    if (bomb) {
        s8 state = bomb->mStateMachine.mState;
        if ((state == 0 || state == 4) && !bomb->mIsCarried && !mOwner->isBombBurning(bomb)) {
            mOwner->mTargetPosition = bomb->mPosition;
            mOwner->walk();
            toBomb.setSub(bomb->mPosition, mOwner->mPosition);
            f32 toBombX = toBomb.x;
            f32 toBombZ = toBomb.z;
            if (__builtin_sqrtf(toBombX * toBombX + toBombZ * toBombZ) >= 1.0f) return;
            bomb->onLift(mOwner->mId);
            changeState(0xB, 1);
            return;
        }
    }
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) stateMgr->mCurrentState->returnToWait(1, 1);
    mBombId = 0;
}

void ShadowLinkStateBomb::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateBomb::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0xB) + 0x1E;
}

void ShadowLinkStateBomb::executePutDown()
{
    AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        Actor* actor = sActorMgr->mTable.findById(mBombId);
        ObjBombS* bomb = sead::DynamicCast<ObjBombS>(actor);
        if (bomb) {
            bomb->onLift(mOwner->mId);
            changeState(0xB, 1);
            return;
        }
        ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
        if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) stateMgr->mCurrentState->returnToWait(1, 1);
    }
}

void ShadowLinkStateBomb::playMoveAnim()
{
    AnimRequest request;
    Actor* actor = sActorMgr->mTable.findById(mBombId);
    ObjBombS* bomb = sead::DynamicCast<ObjBombS>(actor);
    if (!bomb || !bomb->mIsCarried) {
        ShadowLinkState::playMoveAnim();
        return;
    }
    ShadowLinkModel* shadowLinkModel = &mOwner->mLinkModel;
    s32 carryAnim = shadowLinkModel->getAnimIndex(0x59);
    bool isCarryAnim = shadowLinkModel->isAnim(carryAnim);
    if (!isCarryAnim) {
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0xA;
        request.mKeepsPrevMoving = false;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = carryAnim;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        shadowLinkModel->mUpperAnimator->play(&request);
    }
    ShadowLinkModel* shadowLinkModel2 = &mOwner->mLinkModel;
    s32 runAnim = shadowLinkModel2->getAnimIndex(0xA);
    s32 animIndex5 = shadowLinkModel2->getAnimIndex(runAnim);
    Animator* lowerAnimator = shadowLinkModel2->mLowerAnimator;
    s32 trackNum = lowerAnimator->mTrackNum;
    s32 isRunAnim = lowerAnimator->mTracks->mAnim == animIndex5 ? 1 : 0;
    if ((isRunAnim & 1) == 0) {
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0xA;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = runAnim;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&request, 0x20) = trackNum | 0xFF;
        shadowLinkModel2->mLowerAnimator->play(&request);
    }
}

void ShadowLinkStateBomb::playWaitAnim()
{
    Actor* actor = sActorMgr->mTable.findById(mBombId);
    ObjBombS* bomb = sead::DynamicCast<ObjBombS>(actor);
    if (!bomb || !bomb->mIsCarried) {
        mOwner->mLinkModel.playAnim(0, 0xA, 1);
        return;
    }
    mOwner->mLinkModel.playAnim(0x59, 0xA, 1);
}

void ShadowLinkStateBomb::executeApproach()
{
    mOwner->walk();
    Actor* actor = sActorMgr->mTable.findById(mBombId);
    ObjBombS* bomb = sead::DynamicCast<ObjBombS>(actor);
    if ((!bomb || (s32)(bomb->mFuseTimer.mDuration - bomb->mFuseTimer.mTime) > 0x1E) && !isInAttackRange()) return;
    changeState(5, 1);
}

void ShadowLinkStateBomb::exitPutUp(s32 next)
{

}

void ShadowLinkStateBomb::enterPutUp()
{
    f32 x;
    mOwner->mLinkModel.playAnim(0x58, 0xA, 1);
    sead::Vector3f* moveInput = &mOwner->mMoveInput;
    moveInput->x = 0.0f;
    moveInput->y = 0.0f;
    moveInput->z = 0.0f;
    mOwner->mStopsMove = true;
}

s32 ShadowLinkStateBomb::preExecute()
{
    s32 actionFrames = (u16)mActionFrames;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    s32 framesLeft = (s16)(actionFrames - 1);
    mActionFrames = framesLeft;
    if (framesLeft <= 0 && (s32)getRandom()->getU32(0x65) >= 0x32) mActionFrames = (s32)getRandom()->getU32(0xB) + 0x1E;
    return 1;
}

void ShadowLinkStateBomb::exitAttack()
{
    sead::Vector3f throwDirection;
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(mBombId);
    ObjBombS* bomb = sead::DynamicCast<ObjBombS>(actor);
    if (bomb) {
        throwDirection.x = 0.0f;
        throwDirection.y = 0.0f;
        throwDirection.z = 0.0f;
        makeVector(&throwDirection, mOwner->mAngle, 0.25f);
        throwDirection.y = 0.0f;
        bomb->onThrow(mOwner->mId, &throwDirection);
    }
    mBombId = 0;
}

void ShadowLinkStateBomb::exitSearch()
{

}

void ShadowLinkStateBomb::enterAttack()
{
    mOwner->mLinkModel.playAnim(0x5A, 0xA, 1);
    EnemyShadowLink* owner = mOwner;
    s32 angleTo = getAngleTo(&owner->mPosition, sPlayerMgr->mPlayerPosition, owner->mAngle);
    owner->mAngle = angleTo;
    owner->mMoveAngle = angleTo;
}

void ShadowLinkStateBomb::enterSearch()
{
    chooseAttackDistance();
    mOwner->mStance = cShadowLinkStance_Normal;
}

void ShadowLinkStateBomb::exitPutDown(s32 next)
{

}

void ShadowLinkStateBomb::enterPutDown()
{
    s32 ownerId;
    f32 x;
    s32 bombId;
    mOwner->mLinkModel.playAnim(0x7F, 0xA, 1);
    sead::Vector3f* moveInput = &mOwner->mMoveInput;
    s32 itemLevel = 0;
    moveInput->x = 0.0f;
    moveInput->y = 0.0f;
    moveInput->z = 0.0f;
    mOwner->mStopsMove = true;
    EnemyShadowLink* owner = mOwner;
    if (owner->mWeapons.mItemX == cShadowLinkItem_Bomb) {
        itemLevel = owner->mWeapons.mItemLevelX;
    } else if (owner->mWeapons.mItemY == cShadowLinkItem_Bomb) {
        itemLevel = owner->mWeapons.mItemLevelY;
    }
    ownerId = owner->mId;
    Actor* bomb = setBomb(&owner->mPosition, owner->mAngle, 1, &ownerId, itemLevel + 1);
    if ((s32)getRandom()->getU32(0x65) <= 0x32) {
        bombId = 0;
    } else {
        if (!bomb) return;
        bombId = bomb->mId;
    }
    mBombId = bombId;
}

void ShadowLinkStateBomb::exitApproach()
{

}

void ShadowLinkStateBomb::enterApproach()
{
    chooseAttackDistance();
    u32 random = getRandom()->getU32(0x65);
    EnemyShadowLink* owner = mOwner;
    owner->mMove = (ShadowLinkMove)((s32)random <= 0x32 ? 0 : 1);
    if ((s32)random > 0x32) owner->chooseCircle();
    playMoveAnim();
}

void ShadowLinkStateBomb::start()
{
    mOwner->mStance = cShadowLinkStance_Normal;
    chooseAttackDistance();
    mActionFrames = (s32)getRandom()->getU32(0xB) + 0x1E;
    if (mBombId == 0) {
        changeState(0xA, 1);
        return;
    }
    changeState(0xC, 1);
}

void ShadowLinkStateBomb::end()
{
    throwBomb();
    mBombId = 0;
    mOwner->mBombId = 0;
}

StateMachineBase* ShadowLinkStateBomb::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

void ShadowLinkStateBomb::dropItem()
{
    throwBomb();
}

void ShadowLinkStateBomb::throwBomb()
{
    sead::Vector3f throwDirection;
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(mBombId);
    s32 isCarried = data_00727898;
    ObjBombS* bomb = sead::DynamicCast<ObjBombS>(actor);
    if (bomb) {
        isCarried = bomb->mIsCarried;
        if (isCarried != 0) {
            throwDirection.x = 0.0f;
            throwDirection.y = 0.0f;
            throwDirection.z = 0.0f;
            makeVector(&throwDirection, mOwner->mAngle, 0.25f);
            throwDirection.y = 0.0f;
            bomb->onThrow(mOwner->mId, &throwDirection);
            isCarried = 0;
            mBombId = isCarried;
        }
    }
}

ShadowLinkStateBomb::ShadowLinkStateBomb(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateBomb")
{
    mBombId = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateBomb::enterApproach, &ShadowLinkStateBomb::executeApproach, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkStateBomb::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkStateBomb::enterAttack, &ShadowLinkStateBomb::executeAttack, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkStateBomb::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkState::exitEventResult);
    mStateMachine.registerState(cState_PutDown, "cState_PutDown", &ShadowLinkStateBomb::enterPutDown, &ShadowLinkStateBomb::executePutDown, &ShadowLinkStateBomb::exitPutDown);
    mStateMachine.registerState(cState_PutUp, "cState_PutUp", &ShadowLinkStateBomb::enterPutUp, &ShadowLinkStateBomb::executePutUp, &ShadowLinkStateBomb::exitPutUp);
    mStateMachine.registerState(cState_Search, "cState_Search", &ShadowLinkStateBomb::enterSearch, &ShadowLinkStateBomb::executeSearch, (void (ShadowLinkStateBomb::*)(s32))&ShadowLinkStateBomb::exitSearch);
}

bool ShadowLinkStateBomb::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
