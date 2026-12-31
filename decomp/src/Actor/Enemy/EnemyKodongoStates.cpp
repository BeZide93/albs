#include "Actor/Enemy/EnemyKodongoStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKodongo.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/HitAttr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyKodongo::enterDie()
{
    die(-1);
}

// The best shield stops the fire; hitting the player ends the fire that was aimed at them.
bool EnemyKodongo::onFireContact(ContactInfo* contact)
{
    s32 isHit;
    HitAttr* queryAttr = contact->mQueryAttr;
    if (queryAttr && (u16)queryAttr->mWeapon == 4) {
        if ((u32)sPlayerMgr->getItemLevel(1) < 3) {
            isHit = 0;
            return isHit;
        }
        f32 reach = getFireReach(&contact->mPosition, mAimsAtPlayer);
        if (reach >= 0.25f) {
            mFireReach = reach;
            goto L18;
        }
    } else if (!mAimsAtPlayer || !isPlayerId(&contact->mOtherId)) {
        goto L18;
    }
    mHasFireHit = true;
    mFireCollider->mIsEnabled = false;
L18:;
    isHit = 1;
    return isHit;
}

void EnemyKodongo::exitFire(s32 next)
{
    if (next != 6) mFireCollider->mIsEnabled = false;
    xlink::EventELink* event = mBreathEffect.mEvent;
    xlink::HandleELink* id = &mBreathEffect;
    if (event) {
        id = (xlink::HandleELink*)id->mId;
        if ((u32)event->mId == (u32)(s32)id) {
            event->mFlags = event->mFlags & ~0x44 | 8;
            event->killEmitterSet();
        }
    }
}

void EnemyKodongo::exitMove(s32 next)
{
    setAnimSpeed(1.0f);
    mAimsAtPlayer = false;
}

void EnemyKodongo::enterFire()
{
    s32 effect[2];
    s32 frames;
    mFireCollider->mIsEnabled = true;
    updateFireShape(false);
    mFireLength = 0.0f;
    playAnim(5, -1, 0);
    sead::Random* random = &sPadMgr->mRandom;
    if ((u16)mArgs[2] == 0) {
        frames = (s32)random->getU32(0x14) + 0x64;
    } else {
        frames = (s32)random->getU32(0x3C) + 0x78;
    }
    mFireFrames = frames;
    if (!mEventPlayer.mEffects) {
        mBreathEffect.mEvent = NULL;
        mBreathEffect.mId = 0;
    } else {
        xlink::EventELink* event = mBreathEffect.mEvent;
        if (event && event->mId == mBreathEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Breath");
        mBreathEffect = (*(xlink::HandleELink*)effect);
    }
    updateFireEffect(&mBreathEffect);
}

void EnemyKodongo::enterMove()
{
    chooseDirection();
    playAnim(1, -1, 0);
    setAnimSpeed(1.0f);
    s32 frames = (s32)sPadMgr->mRandom.getU32(0x3C) + 0x5A;
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    if (mHasFireHit) {
        mAttackWaitTimer.mDuration = 0xF0;
        mAttackWaitTimer.mRate = 0.004166667f;
        mAttackWaitTimer.mTime = 0;
    }
    mHasFireHit = false;
}

void EnemyKodongo::enterWait()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    s8 prevState = mStateMachine.mPrevState;
    playAnim(0, -1, 0);
    if (prevState != 6) {
        s32 frames = (s32)sPadMgr->mRandom.getU32(0x3C) + 0x3C;
        mStateTimer.mDuration = frames;
        if (frames == 0) {
            mStateTimer.mRate = 0.0f;
        } else {
            mStateTimer.mRate = 1.0f / (f32)(u32)frames;
        }
        mStateTimer.mTime = 0;
        return;
    }
    s32 waitFrames = (u16)mArgs[2] == 0 ? 0xF : 0x3C;
    mStateTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mStateTimer.mTime = 0;
    mHasFired = true;
}

void EnemyKodongo::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) {
        if (mLife > 0) {
            if (!mFiresAfterReaction) {
                mStateMachine.change(cState_Wait);
                return;
            }
            mFiresAfterReaction = false;
            mStateMachine.change(cState_FireSt);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyKodongo::executeToPlayer()
{
    applyGravity(&mVelocity.y, true, getGravity());
    f32 lastFrame = getAnimFrameMax();
    s32 framesLeft = toInt(lastFrame - getAnimFrame());
    approachIn(&mAngle, mTargetAngle, framesLeft);
    if (framesLeft == 0) mStateMachine.change(cState_ToPlayerEd);
}

void EnemyKodongo::exitFireEd(s32 next)
{
    mFireCollider->mIsEnabled = false;
    xlink::EventELink* event = mBreathEndEffect.mEvent;
    xlink::HandleELink* id = &mBreathEndEffect;
    if (event) {
        id = (xlink::HandleELink*)id->mId;
        if ((u32)event->mId == (u32)(s32)id) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            id = (xlink::HandleELink*)(event->mFlags & ~4 | 8);
            event->mFlags = (s32)id;
        }
    }
}

void EnemyKodongo::enterFireEd()
{
    s32 effect[2];
    playAnim(6, -1, 0);
    mFireLength = 0.0f;
    if (!mEventPlayer.mEffects) {
        mBreathEndEffect.mEvent = NULL;
        mBreathEndEffect.mId = 0;
    } else {
        xlink::EventELink* event = mBreathEndEffect.mEvent;
        if (event && event->mId == mBreathEndEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "BreathEnd");
        mBreathEndEffect = (*(xlink::HandleELink*)effect);
    }
    updateFireEffect(&mBreathEndEffect);
}

void EnemyKodongo::enterFireSt()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    playAnim(4, -1, 0);
    sead::Vector3f* vector3f = &mFireCollider->mAttr.mAttackDirection;
    makeVector(vector3f, mAngle, 1.0f);
    vector3f->y = 0.0f;
}

void EnemyKodongo::executeToPlayerEd()
{
    s32 pitch2;
    f32 playerReach;
    s32 pitch;
    applyGravity(&mVelocity.y, true, getGravity());
    if (isAnimEnd()) {
        pitch = 0;
        f32 reach = checkFireReach(&playerReach, NULL, &pitch);
        if (bits(reach) == 0x3F800000 || !(playerReach > reach)) {
            pitch2 = 0;
            mFireReach = checkFireReach(NULL, NULL, &pitch2);
            mStateMachine.change(cState_FireSt);
            return;
        }
        mStateMachine.change(cState_Wait);
    }
}
