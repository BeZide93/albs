#include "Actor/Enemy/ShadowLinkStateItem.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkBottle.hpp"
#include "Actor/Enemy/ShadowLinkFruit.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateItem::init()
{
    ShadowLinkState::init();
}

bool ShadowLinkStateItem::changeState(s8 state, s32 isForced)
{
    bool canChange = canChangeState(state, isForced);
    if (canChange) {
        s8 oldState = mStateMachine.mState;
        if (oldState != -1) {
            StateMachine<ShadowLinkStateItem>::Exit* exit = mStateMachine.mExit;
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
        StateMachine<ShadowLinkStateItem>::Enter* enter = mStateMachine.mEnter;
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

void ShadowLinkStateItem::execute()
{
    mCanChangeWeapon = false;
    mCanChangeState = false;
    mStateMachine.execute();
}

void ShadowLinkStateItem::exitWait()
{

}

void ShadowLinkStateItem::enterWait()
{
    playItemAnim();
    mCanChangeWeapon = false;
    mCanChangeState = false;
}

void ShadowLinkStateItem::start()
{
    mOwner->mStance = cShadowLinkStance_Normal;
    changeState(0, 1);
}

void ShadowLinkStateItem::playItemAnim()
{
    s32 toPlayer;
    EnemyShadowLink* owner = mOwner;
    switch (mItem - 0xE) {
    case 0:
        toPlayer = getAngleTo(&owner->mPosition, sPlayerMgr->mPlayerPosition, owner->mAngle);
        owner->mAngle = toPlayer;
        owner->mMoveAngle = toPlayer;
        mOwner->mLinkModel.playAnim(0x75, 0xA, 1);
        return;
    case 1:
        owner->mLinkModel.playAnim(128, 0xA, 1);
        return;
    case 3: case 4: case 5: case 6: case 12: case 16: case 17:
        owner->mLinkModel.playAnim(0x77, 0xA, 1);
        return;
    case 10:
        owner->mLinkModel.playAnim(0x81, 0xA, 1);
        sSoundMgr->playShadowLinkSE("SE_PL_USE_FRUIT_DAHLIAN", NULL);
        return;
    case 11:
        owner->mLinkModel.playAnim(0x81, 0xA, 1);
        return;
    case 13: case 14:
        owner->mLinkModel.playAnim(0x87, 0xA, 1);
        return;
    case 2: case 7: case 8: case 9: case 15: default:
        owner->mLinkModel.playAnim(0x78, 0xA, 1);
        return;
    }
}

StateMachineBase* ShadowLinkStateItem::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

void ShadowLinkStateItem::executeWait()
{
    s32 drinkEffect[2];
    s32 purpleEffect[2];
    f32* drinkTrack;
    bool isFinished;
    EnemyShadowLink* owner3;
    ShadowLinkBottle* usedBottle;
    s32 useBottle;
    s32 action;
    EnemyShadowLink* owner5;
    f32* fruitTrack;
    f32 fruitFrame;
    f32 fruitPrevFrame;
    f32 fruitEndFrame;
    ShadowLinkFruit* fruit;
    f32* track;
    f32 frame;
    f32 prevFrame;
    f32 endFrame;
    ShadowLinkBottle* bottle;
    EnemyShadowLink* owner;
    AnimTrack* tracks;
    bool isOpening;
    EnemyShadowLink* owner2;
    mOwner->mLinkModel.mCanLookAt = false;
    mCanChangeWeapon = false;
    mCanChangeState = false;
    switch (mItem - 0x11) {
    case 0: case 3: case 9: case 13: case 14:
        track = &mOwner->mLinkModel.mUpperAnimator->mTracks->mFrame;
        frame = *track;
        prevFrame = track[1];
        endFrame = track[3];
        if (!AnimTrack::isFramePassed(10.0f, frame, prevFrame, endFrame)) goto L2F;
        bottle = &mOwner->mWeapons.mBottle;
        bottle->use(0);
        goto L2F;
    case 1:
        owner = mOwner;
        tracks = owner->mLinkModel.mUpperAnimator->mTracks;
        if (tracks->mIsLoop) goto L2F;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L2F;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L2F;
        }
        usedBottle = &owner->mWeapons.mBottle;
        useBottle = field<s32>(field<s32>(usedBottle, 0x0), 0x10);
        action = 0x12;
        break;
    case 2:
        mOwner->turnToCamera();
        isOpening = mOwner->mLinkModel.isAnim(0x77);
        owner2 = mOwner;
        if (isOpening) {
            f32* openTrack = &owner2->mLinkModel.mUpperAnimator->mTracks->mFrame;
            if (AnimTrack::isFramePassed(27.0f, *openTrack, openTrack[1], openTrack[3])) {
                mOwner->mLinkModel.playAnim(0x89, 0xA, 1);
                xlink::UserInstanceELink* effects2 = mOwner->mEventPlayer.mEffects;
                if (effects2) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)purpleEffect), effects2, "DrinkP");
                mOwner->mWeapons.changeWeapon(cShadowLinkWeapon_Sword);
                sSoundMgr->playShadowLinkSE("SE_PL_MEDICINE_PURPRE_START", NULL);
            }
            mOwner->mNoHitTimer = 2;
            return;
        }
        if (!owner2->mLinkModel.isAnim(0x89)) goto L2F;
        drinkTrack = &mOwner->mLinkModel.mUpperAnimator->mTracks->mFrame;
        isFinished = AnimTrack::isFramePassed(45.0f, *drinkTrack, drinkTrack[1], drinkTrack[3]);
        owner3 = mOwner;
        if (!isFinished) {
            f32* drinkTrack2 = &owner3->mLinkModel.mUpperAnimator->mTracks->mFrame;
            if (!AnimTrack::isFramePassed(43.0f, *drinkTrack2, drinkTrack2[1], drinkTrack2[3])) goto L2F;
            xlink::UserInstanceELink* effects = mOwner->mEventPlayer.mEffects;
            if (!effects) goto L2F;
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)drinkEffect), effects, "Drink");
            goto L2F;
        }
        usedBottle = &owner3->mWeapons.mBottle;
        useBottle = field<s32>(field<s32>(usedBottle, 0x0), 0x10);
        action = 0x13;
        break;
    case 7: case 8:
        mOwner->mNoHitTimer = 2;
        owner5 = mOwner;
        if ((s32)mStateMachine.mTimer >= 0x27) {
            owner5->mWeapons.mFruit.use(0);
            ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
            if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
            stateMgr->mCurrentState->returnToWait(1, 1);
            return;
        }
        fruitTrack = &owner5->mLinkModel.mUpperAnimator->mTracks->mFrame;
        fruitFrame = *fruitTrack;
        fruitPrevFrame = fruitTrack[1];
        fruitEndFrame = fruitTrack[3];
        if (!AnimTrack::isFramePassed(31.0f, fruitFrame, fruitPrevFrame, fruitEndFrame)) return;
        fruit = &mOwner->mWeapons.mFruit;
        fruit->setModelVisible(false);
        return;
    case 4: case 5: case 6: case 10: case 11: case 12: default:
        goto L33;
    }
    ((void (*)(s32, s32))useBottle)((s32)usedBottle, action);
L2F:;
    mOwner->mNoHitTimer = 2;
L33:;
    EnemyShadowLink* owner4 = mOwner;
    AnimTrack* tracks2 = owner4->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks2->mIsLoop) {
        if (!(tracks2->mSpeed >= 0.0f)) {
            if (!(tracks2->mFrame <= 0.0f)) return;
        } else if (tracks2->mFrame != tracks2->mEndFrame) {
            return;
        }
        owner4->mStateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1);
    }
}

ShadowLinkStateItem::ShadowLinkStateItem(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateItem")
{
    mItem = cShadowLinkWeapon_PotionRed;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkStateItem::enterWait, &ShadowLinkStateItem::executeWait, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkStateItem::exitWait);
    mStateMachine.registerState(1, "cState_Approach", &ShadowLinkState::enterApproach, &ShadowLinkState::executeApproach, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(5, "cState_Attack", &ShadowLinkState::enterAttack, &ShadowLinkState::executeAttack, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateItem::*)(s32))&ShadowLinkState::exitEventResult);
}

bool ShadowLinkStateItem::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
