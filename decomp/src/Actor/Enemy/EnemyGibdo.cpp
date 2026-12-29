#include "Actor/Enemy/EnemyGibdoParts.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyGibdo.hpp"
#include "Actor/Enemy/EnemyGibdoStates.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/GibdoMode.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_00696768[];
extern s32 data_00696770;
extern s32 data_00696774;
extern s32 data_00696778;
extern s32 data_0069677C;

void EnemyGibdo::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    f32 x;
    if ((u32)((u8)reaction - 0x15) <= 7) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mAngleSpeed = 0;
        playAnim(7, -1, 0);
    }
    if (reaction == cRT_ZeroKnockBack) {
        playAnim(1, -1, 0);
        return;
    }
    s8 kind = damage->mKind;
    if (kind != 1 && (kind != 3 || damage->mElement != 1)) return;
    playAnim(2, -1, 0);
}

EnemyReactionKind EnemyGibdo::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 b30[3];
    EnemyReactionKind v20;
    xlink::EventELink** effect;
    const char* effectName;
    xlink::EventELink* oldEffect;
    s8 kind;
    s32 v = (u8)reaction - 0xE;
    if (mLife <= 0) {
        if ((u8)reaction == 0x1E || (u32)v <= 3) {
            s32 v3 = damage->isFromBehind(0);
            field<s32>(b30, 0x8) = 0x7FFF;
            if (v3 == 0) {
                field<s32>(b30, 0x0) = 0x21;
                field<s32>(b30, 0x4) = 0;
                setDieKnockBack(3, 4, -1, 0.12f, 0.0f, field<s32>(b30, 0x0), field<s32>(b30, 0x4), field<s32>(b30, 0x8));
            } else {
                field<s32>(b30, 0x0) = 0x21;
                field<s32>(b30, 0x4) = 1;
                setDieKnockBack(5, 6, -1, 0.12f, 0.0f, field<s32>(b30, 0x0), field<s32>(b30, 0x4), field<s32>(b30, 0x8));
            }
            if (mLife > 0) goto L30;
        }
        if (reaction != cRT_Fall) {
            mEnemyFlags &= ~0x8000;
            goto L6A;
        }
    }
L30:;
    kind = damage->mKind;
    if (kind == 0xD) {
        playAnim(2, -1, 0);
        mStateMachine.change(cState_Transform);
        effectName = "Trancform";
        effect = &mTransformEffect;
        if (mEventPlayer.mEffects) {
            oldEffect = *effect;
            if (oldEffect && (u32)oldEffect->mId == (u32)(s32)effect[1]) goto LA8;
            goto L4E;
        }
    } else {
        if (kind == 1 || (kind == 3 && damage->mElement == 1)) {
            mEnemyFlags &= ~0xA4;
            if (!mWillTransform) {
                if (!mEventPlayer.mEffects) {
                    mTransformEffect = NULL;
                    mTransformEffectId = 0;
                } else {
                    xlink::EventELink* transformEffect = mTransformEffect;
                    if (transformEffect && transformEffect->mId == mTransformEffectId) transformEffect->fade();
                    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b30, mEventPlayer.mEffects, "Trancform");
                    copy<2>(&mTransformEffect, b30);
                }
            }
            mWillTransform = true;
            return cRT_KnockBack;
        }
        if (reaction == cRT_SandPillarLiftUp) {
            s8 state = mStateMachine.mState;
            if (state == 6 || state == 7) return cRT_None;
        }
        if (damage->mElement != 1) {
            if (((u8)reaction == 0x1E || (u32)v <= 3) && mLife > 0) {
                v20 = cRT_ZeroKnockBack;
                return v20;
            }
            if (reaction == cRT_AttackBack) return cRT_None;
            goto L6A;
        }
        playAnim(2, -1, 0);
        mStateMachine.change(cState_Transform);
        effectName = "Trancform";
        effect = &mTransformEffect;
        if (mEventPlayer.mEffects) {
            oldEffect = *effect;
            if (!oldEffect || (u32)oldEffect->mId != (u32)(s32)effect[1]) goto L4E;
            goto LA8;
        }
    }
    *effect = NULL;
    effect[1] = NULL;
    return cRT_None;
LA8:;
    oldEffect->fade();
L4E:;
    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b30, mEventPlayer.mEffects, effectName);
    copy<2>(effect, b30);
    return cRT_None;
L6A:;
    v20 = reaction;
    return v20;
}

// A wall ahead makes it turn aside and walk along the wall until there is a way through.
bool EnemyGibdo::onCollide(ContactInfo* contact)
{
    s8 state = mStateMachine.mState;
    if (state == 5 || state == 4) {
        f32 x = mForward.x;
        if (x * contact->mNormal.x + mForward.y * contact->mNormal.y + mForward.z * contact->mNormal.z < -0.95f) {
            if ((s8)mBlockedDirection == (s32)((u32)(mAngle + 0x20000000) >> 0x1E)) {
                mIsBlockedAgain = true;
            } else {
                mBlockedForward.x = x;
                mBlockedForward.y = mForward.y;
                mBlockedForward.z = mForward.z;
                mBlockedDirection = (u32)(mTargetAngle + 0x20000000) >> 0x1E;
            }
            s8 state2 = mStateMachine.mState;
            if (state2 != 3) {
                if (state2 != -1) {
                    StateMachine<EnemyGibdo>::Exit* exit = mStateMachine.mExit;
                    if (field<s32>(exit, state2 * 8) == 0) {
                        s32 v = field<s32>(exit, state2 * 8 + 0x4);
                        if ((v & 1) == 0 || v == 0) goto L3F;
                    }
                    (mStateMachine.mOwner->*exit[state2])(3);
                }
            L3F:;
                EventPlayer* events = mStateMachine.mEvents;
                s32 state3 = (u8)mStateMachine.mState;
                mStateMachine.mState = 3;
                mStateMachine.mTimer = 0;
                mStateMachine.mPrevState = state3;
                if (events) {
                    const char* p = ((u32)field<s32>(this, 0x8C4) > 3 ? (sead::SafeString*)(field<s32>(this, 0x8C8) + 0x6C) : (sead::SafeString*)field<s32>(this, 0x8C8))->cstr();
                    mStateMachine.mEvents->start(p);
                }
                s8 state4 = mStateMachine.mState;
                StateMachine<EnemyGibdo>::Enter* enter = mStateMachine.mEnter;
                if (field<s32>(enter, state4 * 8) == 0) {
                    s32 v6 = field<s32>(enter, state4 * 8 + 0x4);
                    if ((v6 & 1) == 0 || v6 == 0) return EnemyBase::onCollide(contact);
                }
                (mStateMachine.mOwner->*enter[state4])();
            }
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyGibdo::calc()
{
    if (mIgnoresHits) {
        u32 time = mIgnoreHitTimer.mTime;
        if (time < mIgnoreHitTimer.mDuration) {
            mIgnoreHitTimer.mTime = (s32)time + 1;
        } else {
            mIgnoresHits = false;
        }
    }
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 8 && state != 9 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    mVelocity.y = -getGravity();
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyGibdo::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyGibdo::filterPush(ContactInfo* contact)
{
    f32 x;
    s8 state = mStateMachine.mState;
    if (state == 5 || state == 4) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr && otherAttr->mLayer == 2 && mForward.x * contact->mNormal.x + mForward.y * contact->mNormal.y + mForward.z * contact->mNormal.z < -0.95f) {
            s32 v = (s32)((u32)(mTargetAngle + 0x20000000) >> 0x1E << 0x1E) + 0x40000000;
            mTargetAngle = (s32)(getRandom()->getU32((s32)(s32)0x80000000) + v) + 0x20000000 >> 0x1E << 0x1E;
            mStateMachine.change(cState_Turn);
        }
    }
    return EnemyBase::filterPush(contact);
}

void EnemyGibdo::executeHide()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Search);
}

void EnemyGibdo::executeTurn()
{
    makeVector(&mVelocity, mAngle, mTurnSpeed);
    mVelocity.y = 0.0f;
    if (chase(&mAngle, mTargetAngle, sEnemyGibdoTurnStep)) mStateMachine.change(cState_Walk);
}

void EnemyGibdo::executeWalk()
{
    f32 toHomeX;
    f32 toHomeZ;
    GibdoMode mode = mMode;
    if (mode != cGibdoMode_Chase) {
        if (mode == cGibdoMode_GoHome) {
            if (!isPlayerInRange(6.0f, 0.0f)) {
                f32 toHomeX2 = mStartPosition.x - mPosition.x;
                f32 toHomeZ2 = mStartPosition.z - mPosition.z;
                if (toHomeX2 * toHomeX2 + toHomeZ2 * toHomeZ2 >= 8.0f) goto L54;
                goto L43;
            }
        } else if (mode != cGibdoMode_Wander || !isPlayerInRange(6.0f, 0.0f)) {
            goto L54;
        }
        mMode = cGibdoMode_Chase;
        mStateMachine.change(cState_Search);
        goto L54;
    }
    toHomeX = mStartPosition.x - mPosition.x;
    toHomeZ = mStartPosition.z - mPosition.z;
    if (toHomeX * toHomeX + toHomeZ * toHomeZ > 16.0f && !isPlayerInRange(8.0f, 0.0f)) {
        mMode = cGibdoMode_GoHome;
        mStateMachine.change(cState_Search);
    }
    if (isPlayerInRange(8.0f, 0.0f)) goto L54;
L43:;
    mMode = cGibdoMode_Wander;
    mStateMachine.change(cState_Search);
L54:;
    if ((f32)(s32)mStateMachine.mTimer > mWalkFrames) mStateMachine.change(cState_Search);
}

EnemyGibdo::EnemyGibdo(ActorParam* param)
    : EnemyBase(param, &sEnemyGibdoParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mTargetAngle = 0;
    mTurnSpeed = 0.0f;
    mMode = cGibdoMode_Wander;
    mWalkFrames = 0.0f;
    mStalfosId = 0;
    copy<2>((void*)mOwnHitDelegate.mFunction, (void*)data_00696768);
    mOwnHitDelegate.mOwner = this;
    s32 v2 = data_00696770;
    s32 v = data_00696774;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v2;
    mOwnCollisionDelegate.mFunction[1] = v;
    s32 v4 = data_00696778;
    s32 v3 = data_0069677C;
    mOwnPushFilterDelegate.mOwner = this;
    mOwnPushFilterDelegate.mFunction[0] = v4;
    mOwnPushFilterDelegate.mFunction[1] = v3;
    mBlockedForward.x = 0.0f;
    mBlockedForward.y = 0.0f;
    mBlockedForward.z = 0.0f;
    mBlockedDirection = 0;
    mBranchCheckFrames = 0;
    mIgnoreHitTimer.mTime = 0;
    mIgnoreHitTimer.mDuration = 0;
    mIgnoreHitTimer.mRate = 1.0f;
    mTransformEffect = NULL;
    mIsBlockedAgain = false;
    mIgnoresHits = false;
    mWillTransform = false;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyGibdoAnimNames[i]);
    }
    startAnim();
    playAnim(0, -1, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyGibdo::enterHide, &EnemyGibdo::executeHide, &EnemyGibdo::exitHide);
    mStateMachine.registerState(cState_Search, "cState_Search", &EnemyGibdo::enterSearch, &EnemyGibdo::executeSearch, NULL);
    mStateMachine.registerState(cState_Turn, "cState_Turn", &EnemyGibdo::enterTurn, &EnemyGibdo::executeTurn, NULL);
    mStateMachine.registerState(cState_TurnAtWall, "cState_TurnAtWall", &EnemyGibdo::enterTurnAtWall, &EnemyGibdo::executeTurnAtWall, NULL);
    mStateMachine.registerState(cState_SearchBranch, "cState_SearchBranch", &EnemyGibdo::enterSearchBranch, &EnemyGibdo::executeSearchBranch, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyGibdo::enterWalk, &EnemyGibdo::executeWalk, NULL);
    mStateMachine.registerState(cState_Transform, "cState_Transform", &EnemyGibdo::enterTransform, &EnemyGibdo::executeTransform, NULL);
    mStateMachine.registerState(cState_WatchStalfos, "cState_WatchStalfos", &EnemyGibdo::enterWatchStalfos, &EnemyGibdo::executeWatchStalfos, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyGibdo::enterReaction, &EnemyGibdo::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyGibdo::enterDie, &EnemyGibdo::executeDie, NULL);
    if (mFlagNums[0] == 0) {
        mStateMachine.change(cState_Search);
    } else if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        mStateMachine.change(cState_Hide);
    }
    updateModel(NULL, 0);
    mEnemyFlags &= ~0x10008000;
    mBodyMask |= 4;
    mStunAnim = 8;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setLaunchAnim(7, -1);
    setSandPillarAnims(7, -1);
    mPushFilter = (EnemyBaseDelegate*)&mOwnPushFilterDelegate;
    mHitCallback = (EnemyBaseDelegate*)&mOwnHitDelegate;
    setKnockBackTurn(0, 0);
    setExtraSphere(&sEnemyGibdoExtraOffset, 0, 0.5f);
}

EnemyGibdo::~EnemyGibdo()
{

}
