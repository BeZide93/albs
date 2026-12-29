#include "Actor/Enemy/EnemyHipLoop.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/EnemyWirtShieldStates.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/HipLoopMaskState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticInitializersObjIceBlock.hpp"
#include "Types.hpp"

extern u8 data_00696D44[];
extern s32 data_00696D4C;
extern s32 data_00696D50;

// Also starts the time in which it doesn't look for the player.
bool EnemyHipLoop::isWayBlocked(sead::Vector3f* target)
{
    sead::Vector3f start;
    s32 end[3];
    s32 query[11];
    start = mPosition;
    s32 x = bits(target->x);
    s32 y = bits(target->y);
    field<s32>(end, 0x8) = bits(target->z);
    field<s32>(end, 0x0) = x;
    field<s32>(end, 0x4) = y;
    start.y += 0.1f;
    field<f32>(end, 0x4) = flt(y) + 0.1f;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x1C) = (s32)end;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x78;
    field<s32>(query, 0x20) = (s32)&start;
    bool isBlocked = sCollisionMgr->checkLine((SweepQuery*)query, 0x3F);
    if (isBlocked) mBlockedTimer = 0x50;
    return isBlocked;
}

void EnemyHipLoop::executeSearch()
{
    sead::Vector3f offset2;
    sead::Vector3f offset;
    f32 x;
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
        offset.setSub(*Actor::getPlayerPosition(), mPosition);
        s32 playerAngle = angleOf(offset);
        mTargetAngle = playerAngle;
        chaseRate(&mAngle, playerAngle, sEnemyHipLoopSearchTurnMin, sEnemyHipLoopSearchTurnMax, 0.5f);
    } else {
        chaseRate(&mAngle, mTargetAngle, 0x16C16C1 >> 1, 0x16C16C1, 0.5f);
        if (getAnim() == 0xB) playAnim(2, -1, 0);
        updateSpeed(0.1f);
        u32 time2 = mSearchTimer.mTime;
        if (mSearchTimer.mDuration <= time2) {
            if (!mHasTouchedWall) {
                offset2.x = 0.0f;
                offset2.y = 0.0f;
                offset2.z = -0.3f;
                rotateY(&offset2, (u32)(mAngle + 0x20000000) >> 0x1E << 0x1E);
                mHomePosition.setAdd(mPosition, offset2);
            }
            mStateMachine.change(cState_Wait);
            return;
        }
        mSearchTimer.mTime = (s32)time2 + 1;
    }
}

void EnemyHipLoop::postCalc(s32 result)
{
    updateMask();
    EnemyBase::postCalc(result);
}

void EnemyHipLoop::enterDie()
{
    die(-1);
}

void EnemyHipLoop::updateSpeed(f32 targetSpeed)
{
    s8 state = mStateMachine.mState;
    f32 rate = 0.05f;
    f32 y = mVelocity.y;
    if (state == 2) {
        rate = 0.07f;
    } else if (state == 0) {
        rate = 0.2f;
    }
    f32 speed = mSpeed;
    f32 newSpeed = speed + (targetSpeed - speed) * rate;
    mSpeed = newSpeed;
    setVelocity(mAngle, newSpeed);
    mVelocity.y = y;
}

void EnemyHipLoop::enterMove()
{
    playAnim(1, -1, 0);
    s32 frames = (s32)getRandom()->getU32(0x78) + 0x3C;
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    u32 turn = sGlobalRandom->getU32(0x5A);
    mTargetAngle = ((s32)turn - 0x2D) * 0xB60B60 + mTargetAngle;
}

void EnemyHipLoop::enterWait()
{
    playAnim(0, -1, 0);
    s32 frames = (s32)getRandom()->getU32(0x78) + 0x78;
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    mHasTouchedWall = false;
}

void EnemyHipLoop::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 5 : 2);
}

f32 EnemyHipLoop::getDamageRate(HitInfo* hit)
{
    f32 rate;
    HitKind kind = hit->mKind;
    if (kind != cHitKind_Bomber && mMaskState == cHipLoopMaskState_Worn) {
        HitInfo* hit2 = mHit;
        HitKind v = kind;
        s32 v2 = 5;
        if (v != v2) {
            v = kind;
            v2 = 8;
        }
        if (v != v2) {
            v = kind;
            v2 = 0xE;
        }
        if (v == v2) {
            if (!hit2 || !isMaskHit(&hit2->mPosition)) return 1.0f;
            mHasGuarded = true;
            HitKind kind2 = hit->mKind;
            if (kind2 == cHitKind_Sword) {
                sPlayerMgr->startSwordRecoil(&mPosition, false, 0.3f);
            } else if (kind2 == cHitKind_Hammer) {
                sPlayerMgr->startHammerRecoil(&mPosition, 0.3f);
            } else if (kind2 == cHitKind_Net) {
                sPlayerMgr->startNetRecoil(&mPosition, 0.3f);
            }
            rate = 0.0f;
        } else {
            if (!hit2) return 1.0f;
            u8 layer = hit2->mLayer;
            if ((layer != 0xC && layer != 3) || !isMaskHit(&hit2->mPosition)) return 1.0f;
            rate = 0.0f;
            mHasGuarded = true;
        }
        return rate;
    }
    return 1.0f;
}

void EnemyHipLoop::updateMask()
{
    sead::Vector3f tipPosition;
    HipLoopMaskState maskState = mMaskState;
    if (maskState == cHipLoopMaskState_Worn) {
        mMask->update(NULL, NULL, NULL);
    } else if (maskState == cHipLoopMaskState_Pulled) {
        Actor* actor = sActorMgr->mTable.findById(mPullingHookShotId);
        if (actor) {
            Actor* hookShot = (Actor*)actor->checkDerivedRuntimeTypeInfo(ObjHookShot::getRuntimeTypeInfoStatic());
            if (hookShot) hookShot = actor;
            if (hookShot && ((ObjHookShot*)hookShot)->getTipPosition(&tipPosition, 0.0f)) {
                PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                if (sPlayerMgr2) {
                    chaseRate(&mMaskAngleY, *sPlayerMgr2->mPlayerAngle + (s32)(s32)0x80000000, 0xB60B60, 0x7FFFFFFF, 0.8f);
                    chaseRate(&mMaskAngleX, 0, 0xB60B60, 0x7FFFFFFF, 0.8f);
                    tipPosition.y += 0.5f;
                    chaseRate(&mMaskPosition, tipPosition, 0.5f, 0.01f, 3.40282347e38f);
                    goto L8A;
                }
            }
        }
        dropMask();
    } else {
        if (maskState != cHipLoopMaskState_Falling) goto L8D;
        f32 gravity = getGravity();
        f32 velocityY = mMaskVelocity.y - gravity;
        f32 minVelocityY = -getMaxFallSpeed();
        if (velocityY < minVelocityY) velocityY = minVelocityY;
        mMaskVelocity.y = velocityY;
        mMaskPosition.setAdd(mMaskPosition, mMaskVelocity);
        f32 maskAlpha = mMaskAlpha;
        f32 newAlpha = maskAlpha + -maskAlpha * 0.05f;
        mMaskAlpha = newAlpha;
        mMask->mModel->mAlpha = newAlpha;
        if (mMaskAlpha <= 0.1f) {
            mMask->mModel->setVisible(false);
            mMaskState = cHipLoopMaskState_Gone;
            goto L8D;
        }
    }
L8A:;
    if (mMaskState == cHipLoopMaskState_Worn) return;
L8D:;
    mMask->update(&mMaskPosition, &mMaskAngleY, &mMaskAngleX);
}

void EnemyHipLoop::enterSearch()
{
    f32 x;
    if (getAnim() == 5) {
        playAnim(0xB, 0xA, 0);
    } else {
        playAnim(0xB, -1, 0);
    }
    mStateTimer.mDuration = 0x50;
    mStateTimer.mRate = 0.0125f;
    mStateTimer.mTime = 0;
    s32 frames = (s32)getRandom()->getU32(0x1E) + 0x3C;
    mSearchTimer.mDuration = frames;
    if (frames == 0) {
        mSearchTimer.mRate = 0.0f;
    } else {
        mSearchTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mSearchTimer.mTime = 0;
    mSpeed = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
}

bool EnemyHipLoop::findPlayer()
{
    sead::Vector3f toPlayer;
    s32 difference[2];
    f32 x;
    if (!mHasTouchedWall && mBlockedTimer == 0) {
        if (!mAlwaysFindsPlayer && (getPlayerDistanceSq() >= 2.25f || isWayBlocked(Actor::getPlayerPosition()))) {
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            s32 angle = mAngle;
            field<s32>(difference, 0x0) = angle - angleOf(toPlayer);
            s32 absDifference = absAngle((s32*)difference);
            if ((u32)absDifference > (u32)sEnemyHipLoopSightAngle) return false;
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 deltaX = mHomePosition.x - playerPosition->x;
            f32 deltaZ = mHomePosition.z - playerPosition->z;
            if (deltaX * deltaX + deltaZ * deltaZ >= 6.25f || isWayBlocked(Actor::getPlayerPosition())) return false;
        }
        return true;
    }
    return false;
}

// The mask jumps off to one side and fades out.
void EnemyHipLoop::dropMask()
{
    sead::Vector3f velocity;
    f32 x;
    bool goesLeft = checkChance(0x32);
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.05f;
    rotateY(&velocity, mMaskAngleY + (s32)(goesLeft ? (void*)0x2AAAAAAA : (void*)(s32)0xD5555555));
    mMaskVelocity = velocity;
    mMaskVelocity.y = 0.5f;
    mMask->mFollowsOwnerScale = false;
    mMaskState = cHipLoopMaskState_Falling;
}

void EnemyHipLoop::enterReaction()
{

}

void EnemyHipLoop::executePersonaShock()
{
    if (isAnimEnd()) mStateMachine.change(cState_Search);
}

void EnemyHipLoop::exitPersonaShock(s32 next)
{
    mEnemyFlags |= 128;
}

void EnemyHipLoop::enterPersonaShock()
{
    playAnim(3, -1, 0);
    mEnemyFlags &= ~128;
}

void EnemyHipLoop::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction != cRT_AttackBack) return;
    changeAnim(5, -1, 0);
    mHomePosition = mPosition;
}

EnemyReactionKind EnemyHipLoop::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 effect[2];
    f32 x;
    if (reaction == cRT_DrinkPurple) {
    } else {
        if (mMaskState == cHipLoopMaskState_Worn) {
            if (isMaskHit(&damage->mPosition) && (u8)damage->mKind == 9) {
                mMaskHookShotId = mHookShotId;
                mMaskState = cHipLoopMaskState_Pulled;
                sead::Vector3f* ownerPosition = mMask->getOwnerPosition();
                mMaskPosition.x = ownerPosition->x;
                mMaskPosition.y = ownerPosition->y;
                mMaskPosition.z = ownerPosition->z;
                mMaskAngleY = mAngle;
                mMaskAngleX = 0;
                startInvalidEffect(mHit);
                playReflectSound(damage->mKind, 0);
                mStateMachine.change(cState_PersonaShock);
                playSE(sead::SafeString("SE_HipLoopPersona_STOLEN"), NULL);
                return cRT_None;
            }
            if ((u8)damage->mKind == 0xF) {
                setKnockBackAnim(6, -1, 0x7FFF);
                xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Break");
                playSE(sead::SafeString("SE_HipLoopPersona_BREAK"), NULL);
                dropMask();
            } else if (isMaskHit(&damage->mPosition) && (u8)damage->mKind == 0xA) {
                setKnockBackAnim(4, -1, 0x7FFF);
                startInvalidEffect(mHit);
                playReflectSound(damage->mKind, 0);
                return (EnemyReactionKind)33;
            }
        }
        if (!mHasGuarded) {
            setKnockBackAnim(6, -1, 0x7FFF);
        } else {
            setKnockBackAnim(4, -1, 0x7FFF);
            playReflectSound(damage->mKind, 0);
        }
    }
    mStatus |= 128;
    return reaction;
}

void EnemyHipLoop::calc()
{
    mHasGuarded = false;
    u16 blockedTimer = mBlockedTimer;
    if (blockedTimer != 0) mBlockedTimer = blockedTimer - 1;
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 4 && state != 5 && state != 3 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
    mHasTouchedWall = false;
    setShapeAttribute(mBodyShape, 0, 0, 1);
    setShapeAttribute(mBody2Shape, 0, 0, 1);
}

void EnemyHipLoop::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyHipLoop::onCollide(ContactInfo* contact)
{
    sead::Vector3f offset3;
    sead::Vector3f offset2;
    sead::Vector3f offset;
    s32 difference;
    s32 turn;
    s32 newAngle;
    f32 x;
    s32 angle;
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f) {
        s32 wallAngle = angleOf(contact->mNormal);
        s32 backAngle = mAngle + (s32)(s32)0x80000000;
        difference = backAngle - wallAngle;
        s32 absDifference = absAngle(&difference);
        if (!mHasTouchedWall && absDifference < sEnemyHipLoopWallAngle) {
            offset.setSub(*Actor::getPlayerPosition(), mPosition);
            s32 direction = (u32)(mAngle + 0x20000000) >> 0x1E;
            s32 playerDirection = (u32)(angleOf(offset) + 0x20000000) >> 0x1E;
            mHasTouchedWall = true;
            turn = mAngle - mTargetAngle;
            s32 absTurn = absAngle(&turn);
            if ((u32)absTurn < 0xB60B60) {
                if ((u8)mStateMachine.mState == cState_Search) {
                    if (direction != playerDirection) {
                        s32 v9 = playerDirection != 1 ? 1 : 0;
                        if ((v9 & direction) != 0) {
                            newAngle = playerDirection << 0x1E;
                            goto L73;
                        }
                    }
                    if ((s32)((u32)(wallAngle + 0x20000000) >> 0x1E) != (s32)((u32)(backAngle + 0x20000000) >> 0x1E)) goto L74;
                    angle = mAngle;
                    newAngle = (((direction ^ 1) & 2) == 0 ? ((f32)(u32)angle * 8.381903e-8f < 180.0f ? 1 : 3) : ((f32)(u32)angle * 8.381903e-8f < 90.0f && (f32)(u32)angle * 8.381903e-8f > 270.0f ? 2 : 0)) << 0x1E;
                L73:;
                    mTargetAngle = newAngle;
                L74:;
                    offset2.x = 0.0f;
                    offset2.y = 0.0f;
                    offset2.z = -0.3f;
                    rotateY(&offset2, (u32)(wallAngle + 0x20000000) >> 0x1E << 0x1E);
                    mHomePosition.setAdd(mPosition, offset2);
                } else {
                    bool turnsBack = checkChance(0x46);
                    if (!turnsBack) {
                        offset3.setSub(mHomePosition, mPosition);
                        mTargetAngle = angleOf(offset3);
                    } else {
                        mTargetAngle = backAngle;
                        u32 spread = sGlobalRandom->getU32(0x5A);
                        mTargetAngle = ((s32)spread - 0x2D) * 0xB60B60 + mTargetAngle;
                    }
                }
            }
        }
    }
    return EnemyBase::onCollide(contact);
}

void EnemyHipLoop::executeMove()
{
    sead::Vector3f toHome;
    f32 x;
    chaseRate(&mAngle, mTargetAngle, sEnemyHipLoopMoveTurnMin, sEnemyHipLoopMoveTurnMax, 0.2f);
    updateSpeed(0.04f);
    if (!findPlayer()) {
        f32 deltaX = mHomePosition.x - mPosition.x;
        f32 deltaZ = mHomePosition.z - mPosition.z;
        if (deltaX * deltaX + deltaZ * deltaZ > 4.0f) {
            if (mStateTimer.mTime < 0x78) {
                s32 frames = (s32)getRandom()->getU32(0x78) + 0x3C;
                mStateTimer.mDuration = frames;
                if (frames == 0) {
                    mStateTimer.mRate = 0.0f;
                } else {
                    mStateTimer.mRate = 1.0f / (f32)(u32)frames;
                }
                mStateTimer.mTime = 0;
            }
            toHome.setSub(mHomePosition, mPosition);
            mTargetAngle = angleOf(toHome);
        }
        u32 time = mStateTimer.mTime;
        if (time >= mStateTimer.mDuration) {
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Search);
    }
}

void EnemyHipLoop::executeWait()
{
    s32 newState;
    updateSpeed(0.0f);
    if (findPlayer()) {
        newState = 2;
    } else {
        u32 time = mStateTimer.mTime;
        if (time < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time + 1;
            return;
        }
        newState = 1;
    }
    mStateMachine.change(newState);
}

EnemyHipLoop::EnemyHipLoop(ActorParam* param)
    : EnemyBase(param, &sEnemyHipLoopParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mSearchTimer.mTime = 0;
    mSearchTimer.mDuration = 0;
    mSearchTimer.mRate = 1.0f;
    mSpeed = 0.0f;
    mMaskAlpha = 1.0f;
    mMask = new EnemyJointModel(this, "nose", 0, "HipLoop_Mask", NULL, 0, NULL, 0, 0xB);
    mMaskState = cHipLoopMaskState_Worn;
    mMaskHookShotId = 0;
    copy<2>((void*)mOwnCollisionDelegate.mFunction, (void*)data_00696D44);
    mOwnCollisionDelegate.mOwner = this;
    mHomePosition = mPosition;
    mMaskPosition = *&sead::Vector3f::zero;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mMaskVelocity.z = sead::Vector3f::zero.z;
    mMaskVelocity.x = x5;
    mMaskVelocity.y = y;
    mMaskAngleY = 0;
    mMaskAngleX = 0;
    mTargetAngle = 0;
    mBlockedTimer = 0;
    mHasGuarded = false;
    mHasTouchedWall = false;
    s32 args = (u16)param->mArgs[1];
    if (args != 0) args = 1;
    mAlwaysFindsPlayer = args;
    createAnim(0xC);
    for (s32 i = 0; i < 0xC; i++) {
        addAnim(i, sEnemyHipLoopAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mMask->update(NULL, NULL, NULL);
    s32 v12 = data_00696D4C;
    s32 v13 = data_00696D50;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v12;
    mOwnCollisionDelegate.mFunction[1] = v13;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    mAngle = toInt((sGlobalRandom->getF32() * 360.0f + -180.0f) * 11930464.0f);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyHipLoop::enterWait, &EnemyHipLoop::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyHipLoop::enterMove, &EnemyHipLoop::executeMove, NULL);
    mStateMachine.registerState(cState_Search, "cState_Search", &EnemyHipLoop::enterSearch, &EnemyHipLoop::executeSearch, NULL);
    mStateMachine.registerState(cState_PersonaShock, "cState_PersonaShock", &EnemyHipLoop::enterPersonaShock, &EnemyHipLoop::executePersonaShock, &EnemyHipLoop::exitPersonaShock);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyHipLoop::enterReaction, &EnemyHipLoop::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyHipLoop::enterDie, &EnemyHipLoop::executeDie, NULL);
    if (!checkChance(0x32)) {
        mStateMachine.change(cState_Move);
    } else {
        mStateMachine.change(cState_Wait);
    }
    mEnemyFlags |= 0x8000;
    setKnockBackAnim(6, -1, 0x7FFF);
    mStunAnim = 9;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    setLaunchAnim(0xA, -1);
    setFallAnim(0xA);
    setDieKnockBack(7, 8, -1, 0.25f, 0.02f, 32, false, 0x7FFF);
}

EnemyHipLoop::~EnemyHipLoop()
{

}

// False for hits near the point 0.4 behind it.
bool EnemyHipLoop::isMaskHit(sead::Vector3f* position)
{
    sead::Vector3f offset;
    sead::Vector3f maskPosition;
    f32 x;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.4f;
    rotateY(&offset, mAngle + (s32)(s32)0x80000000);
    maskPosition.setAdd(mPosition, offset);
    f32 deltaX = position->x - maskPosition.x;
    f32 deltaZ = position->z - maskPosition.z;
    return __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ) < 0.5f ? 0 : 1;
}
