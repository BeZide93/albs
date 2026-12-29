#include "Actor/Enemy/ShadowLinkStateShield.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyShadowLinkAim.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ShadowLinkStateShield::init()
{
    ShadowLinkState::init();
}

void ShadowLinkStateShield::executeGuard()
{
    mOwner->mNoHitTimer = 2;
    if (isShadowLinkIceStage()) mOwner->mIceFrictionRate = 2.0f;
    StateMachineBase* stateMachine = getStateMachine();
    if (stateMachine->mTimer <= 5) {
        EnemyShadowLink* owner = mOwner;
        if (owner->mWeapons.mShield.mIsPushedBack) owner->mVelocity = mKnockBackVelocity;
    }
    EnemyShadowLink* owner2 = mOwner;
    AnimTrack* tracks = owner2->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        tracks = (AnimTrack*)&owner2->mWeapons.mShield;
        if (!owner2->mWeapons.mShield.mHasGuarded) {
            tracks = (AnimTrack*)field<s32>(tracks, 0x4C);
            if (!tracks) {
                ShadowLinkStateMgr* stateMgr = owner2->mStateMgr;
                tracks = (AnimTrack*)stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1);
                if (tracks) stateMgr->mCurrentState->returnToWait(1, 1);
            }
        }
    }
}

bool ShadowLinkStateShield::changeState(s8 state, s32 isForced)
{
    bool canChange = canChangeState(state, isForced);
    if (canChange) {
        s8 oldState = mStateMachine.mState;
        if (oldState != -1) {
            StateMachine<ShadowLinkStateShield>::Exit* exit = mStateMachine.mExit;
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
        StateMachine<ShadowLinkStateShield>::Enter* enter = mStateMachine.mEnter;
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

void ShadowLinkStateShield::chooseNextStateOrLower()
{
    s32 v8;
    ShadowLinkStateMgr* stateMgr;
    mOwner->startBrace(0x1E, 0);
    EnemyShadowLink* owner = mOwner;
    if (owner->mAngle == owner->mTargetAngle && (isState(0) || isState(2) || isState(1))) {
        if (!mOwner->isPlayerBehindAim()) {
            if (sPlayerMgr->isPlayerState(0x2B) || sPlayerMgr->isPlayerState(0x2C) || sPlayerMgr->isPlayerState(0x2F) || sPlayerMgr->isPlayerState(0x2E)) {
                EnemyShadowLink* owner2 = mOwner;
                if (0x40200000 <= bits(owner2->mPlayerDistance) && !owner2->mIsOnCrackedIce && (u32)sPlayerMgr->getItemLevel(0x2C) >= 3 && mOwner->mPlayerDistance < 8.0f) return;
            }
            if (mHoldTimer > 0) {
                if (!isInAttackRange()) {
                    StateMachineBase* stateMachine = getStateMachine();
                    if ((s32)stateMachine->mTimer < mWaitTime) return;
                    if ((s32)getRandom()->getU32(0x65) <= 0x50) {
                        v8 = 1;
                        stateMgr = mOwner->mStateMgr;
                        if (stateMgr->changeWeapon((ShadowLinkWeaponKind)v8, v8)) goto LA7;
                        return;
                    }
                } else {
                    StateMachineBase* stateMachine7 = getStateMachine();
                    if (stateMachine7->mTimer < 0x1E) return;
                    if ((s32)getRandom()->getU32(0x65) > 0x32) {
                        v8 = 1;
                        stateMgr = mOwner->mStateMgr;
                        if (!stateMgr->changeWeapon((ShadowLinkWeaponKind)v8, v8)) return;
                        goto LA7;
                    }
                }
                changeState(1, 1);
                return;
            }
            v8 = 1;
            stateMgr = mOwner->mStateMgr;
            if (!stateMgr->changeWeapon((ShadowLinkWeaponKind)v8, v8)) return;
        } else {
            v8 = 1;
            stateMgr = mOwner->mStateMgr;
            if (!stateMgr->changeWeapon((ShadowLinkWeaponKind)v8, v8)) return;
        }
    LA7:;
        stateMgr->mCurrentState->returnToWait(v8, 1);
    }
}

void ShadowLinkStateShield::execute()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void ShadowLinkStateShield::resetHoldTimer()
{
    mHoldTimer = (s32)getRandom()->getU32(0x1F) + 0x1E;
}

void ShadowLinkStateShield::playMoveAnim()
{

}

void ShadowLinkStateShield::playWaitAnim()
{
    AnimRequest request;
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Brace && !owner->mLinkModel.isAnim(0x13)) {
        ShadowLinkModel* shadowLinkModel = &mOwner->mLinkModel;
        s32 raiseAnim = shadowLinkModel->getAnimIndex(0x13);
        if (!shadowLinkModel->isAnim(raiseAnim)) {
            request.mTrackNum = 0;
            request.mTrackNumMax = 3;
            request.mTracks = &request.mTrackBuffer[0];
            request.mBlendFrames = 0xA;
            request.mKeepsPrevMoving = false;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mAnim = raiseAnim;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            shadowLinkModel->mUpperAnimator->play(&request);
        }
    }
}

void ShadowLinkStateShield::executeApproach()
{
    mOwner->walk();
}

void ShadowLinkStateShield::exitGuard(s32 next)
{

}

void ShadowLinkStateShield::enterGuard()
{
    sead::Vector3f knockBack;
    sead::Vector3f direction;
    sead::Vector3f fromAttacker;
    f32 x;
    mKnockBackVelocity.x = 0.0f;
    mKnockBackVelocity.y = 0.0f;
    mKnockBackVelocity.z = 0.0f;
    EnemyShadowLink* owner = mOwner;
    if (owner->mWeapons.mShield.mIsPushedBack) {
        makeVector(&knockBack, owner->mAngle, -0.2f);
        knockBack.y = 0.0f;
        Actor* attacker = sActorMgr->mTable.findById(mOwner->mWeapons.mShield.mAttackerId);
        attacker = sead::DynamicCast<Actor>(attacker);
        if (!attacker) {
            mOwner->mVelocity = knockBack;
        } else {
            s32 parentId = attacker->mParentId;
            if (parentId == 0) parentId = sPlayerMgr->getPlayerId();
            Actor* parentActor = sActorMgr->mTable.findById(parentId);
            Actor* attackerParent = sead::DynamicCast<Actor>(parentActor);
            EnemyShadowLink* owner2 = mOwner;
            if (attackerParent) attacker = attackerParent;
            fromAttacker.setSub(owner2->mPosition, attacker->mPosition);
            f32 fromAttackerX = fromAttacker.x;
            f32 fromAttackerY = fromAttacker.y;
            f32 fromAttackerZ = fromAttacker.z;
            direction.x = fromAttackerX;
            direction.y = fromAttackerY;
            direction.z = fromAttackerZ;
            f32 knockBackX = knockBack.x;
            f32 knockBackY = knockBack.y;
            f32 knockBackZ = knockBack.z;
            if (!(fromAttackerX * knockBackX + fromAttackerY * knockBackY + fromAttackerZ * knockBackZ > 0.0f)) {
                sead::Vector3f* velocity = &mOwner->mVelocity;
                velocity->x = knockBackX;
                velocity->y = knockBackY;
                velocity->z = knockBackZ;
            } else {
                direction.normalize();
                direction.setMul(direction, 0.2f);
                knockBack = direction;
                mOwner->mVelocity = direction;
            }
        }
        knockBack.y = 0.0f;
        f32 z3 = knockBack.z;
        mKnockBackVelocity.x = knockBack.x;
        mKnockBackVelocity.y = 0.0f;
        mKnockBackVelocity.z = z3;
    }
    mWaitTime = 0xA;
    mOwner->mLinkModel.playAnim(0x15, 0xA, 1);
    mOwner->mNoHitTimer = 2;
}

s32 ShadowLinkStateShield::preExecute()
{
    AnimRequest request;
    chooseNextStateOrLower();
    if (mOwner->mLinkModel.isAnim(0x13)) {
        EnemyShadowLink* owner = mOwner;
        AnimTrack* tracks = owner->mLinkModel.mUpperAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) return 1;
            } else if (frame != tracks->mEndFrame) {
                return 1;
            }
            s32 holdAnim = owner->mLinkModel.getAnimIndex(0x14);
            if (!owner->mLinkModel.isAnim(holdAnim)) {
                request.mTrackNumMax = 3;
                request.mTracks = &request.mTrackBuffer[0];
                request.mBlendFrames = 0xA;
                request.mKeepsPrevMoving = false;
                request.mTrackNum = 1;
                request.mTrackBuffer[0].mAnim = holdAnim;
                request.mTrackBuffer[0].mStartFrame = 0.0f;
                request.mTrackBuffer[0].mSpeed = 1.0f;
                request.mTrackBuffer[0].mEndFrame = -1.0f;
                request.mTrackBuffer[0].mWeight = 1.0f;
                request.mTrackBuffer[0].mLoops = -1;
                owner->mLinkModel.mUpperAnimator->play(&request);
            }
        }
    }
    return 1;
}

void ShadowLinkStateShield::postExecute()
{
    mCanChangeWeapon = false;
}

void ShadowLinkStateShield::exitApproach()
{

}

void ShadowLinkStateShield::enterApproach()
{
    mWaitTime = (s32)getRandom()->getU32(0x1F) + 0x1E;
}

void ShadowLinkStateShield::changeAfterHold()
{

}

void ShadowLinkStateShield::start()
{
    sead::Vector3f toPlayer;
    f32 x;
    s32 angle;
    toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
    f32 toPlayerZ = toPlayer.z;
    f32 toPlayerX = toPlayer.x;
    if (toPlayerZ == 0.0f && toPlayerX == 0.0f) {
        angle = 0;
    } else if (!(toPlayerZ >= 0.0f)) {
        if (!(toPlayerX >= 0.0f)) {
            if (!(toPlayerZ <= toPlayerX)) {
                angle = (s32)(s32)0xC0000000 - atanTable(toPlayerZ / toPlayerX);
            } else {
                angle = atanTable(toPlayerX / toPlayerZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-toPlayerZ >= toPlayerX)) {
            angle = atanTable(-toPlayerZ / toPlayerX) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(toPlayerX / -toPlayerZ);
        }
    } else if (!(toPlayerX >= 0.0f)) {
        if (!(toPlayerZ >= -toPlayerX)) {
            angle = atanTable(toPlayerZ / -toPlayerX) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-toPlayerX / toPlayerZ);
        }
    } else if (!(toPlayerZ >= toPlayerX)) {
        angle = 0x40000000 - atanTable(toPlayerZ / toPlayerX);
    } else {
        angle = atanTable(toPlayerX / toPlayerZ);
    }
    mOwner->mTargetAngle = (u32)(degToAngle(22.5f) + angle) >> 0x1D << 0x1D;
    mOwner->mWeapons.use(0);
    mOwner->startBrace(0x1E, 0);
    mOwner->mLinkModel.playAnim(0x13, 0xA, 1);
    sSoundMgr->playShadowLinkSE("SE_PL_Shield_UP", NULL);
    changeState(mOwner->mPlayerDistance <= 2.0f ? 2 : 1, 1);
    resetHoldTimer();
}

StateMachineBase* ShadowLinkStateShield::getStateMachine()
{
    return (StateMachineBase*)&mStateMachine;
}

ShadowLinkStateShield::ShadowLinkStateShield(EnemyShadowLink* owner)
    : ShadowLinkState(owner, "EnemyShadowLinkStateShield")
{
    f32 x;
    mKnockBackVelocity.x = 0.0f;
    mKnockBackVelocity.y = 0.0f;
    mKnockBackVelocity.z = 0.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    EnemyShadowLink* owner2 = mOwner;
    mEventPlayer.mModel = owner2->mLinkModel.mModel;
    mEventPlayer.mAnimator = owner2->mLinkModel.mUpperAnimator;
    mEventPlayer.unk34 = 0xB0;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(0, "cState_Wait", &ShadowLinkState::enterWait, &ShadowLinkState::executeWait, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitWait);
    mStateMachine.registerState(cState_Approach, "cState_Approach", &ShadowLinkStateShield::enterApproach, &ShadowLinkStateShield::executeApproach, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkStateShield::exitApproach);
    mStateMachine.registerState(2, "cState_Away", &ShadowLinkState::enterAway, &ShadowLinkState::executeAway, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitAway);
    mStateMachine.registerState(3, "cState_Reaction", &ShadowLinkState::enterReaction, &ShadowLinkState::executeReaction, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitReaction);
    mStateMachine.registerState(4, "cState_Die", &ShadowLinkState::enterDie, &ShadowLinkState::executeDie, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitDie);
    mStateMachine.registerState(5, "cState_Attack", &ShadowLinkState::enterAttack, &ShadowLinkState::executeAttack, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitAttack);
    mStateMachine.registerState(6, "cState_Piyori", &ShadowLinkState::enterPiyori, &ShadowLinkState::executePiyori, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitPiyori);
    mStateMachine.registerState(7, "cState_TornadoPiyori", &ShadowLinkState::enterTornadoPiyori, &ShadowLinkState::executeTornadoPiyori, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitTornadoPiyori);
    mStateMachine.registerState(8, "cState_BoomerangPull", &ShadowLinkState::enterBoomerangPull, &ShadowLinkState::executeBoomerangPull, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitBoomerangPull);
    mStateMachine.registerState(9, "cState_EventResult", &ShadowLinkState::enterEventResult, &ShadowLinkState::executeEventResult, (void (ShadowLinkStateShield::*)(s32))&ShadowLinkState::exitEventResult);
    mStateMachine.registerState(cState_Guard, "cState_Guard", &ShadowLinkStateShield::enterGuard, &ShadowLinkStateShield::executeGuard, &ShadowLinkStateShield::exitGuard);
    changeState(1, 1);
}

bool ShadowLinkStateShield::isState(s32 state)
{
    return mStateMachine.mState == state ? 1 : 0;
}
