#include "Actor/Enemy/EnemyGueldMan.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_006968FC[];

bool EnemyGueldMan::preCalc()
{
    s32 v2 = Actor::preCalc();
    if ((u8)mStateMachine.mState == cState_RunAway) {
        if (v2 == 0 && !isInRange()) mIsDead = true;
        if (mHasTouchedWall && !isSphereInView(sWorldRenderer, &mPosition, 1.2f)) mIsDead = true;
    }
    mHasTouchedWall = false;
    return v2;
}

// The mesh GueldMan1 is cut off for the sand, GueldMan2 is the whole body.
void EnemyGueldMan::setModelVisible(bool isInSand)
{
    ActorModel* model2;
    s32 lastMesh;
    s32 isLastVisible;
    if (mModel) {
        s32 sandMesh = mModel->findMesh("GueldMan1");
        s32 faceMesh = mModel->findMesh("GueldMan1_face");
        s32 wholeMesh = mModel->findMesh("GueldMan2");
        ActorModel* model = mModel;
        if (!isInSand) {
            model->setMeshVisible(false, sandMesh);
            mModel->setMeshVisible(false, faceMesh);
            model2 = mModel;
            lastMesh = wholeMesh;
            isLastVisible = 1;
        } else {
            model->setMeshVisible(true, sandMesh);
            mModel->setMeshVisible(true, faceMesh);
            model2 = mModel;
            lastMesh = wholeMesh;
            isLastVisible = 0;
        }
        model2->setMeshVisible(isLastVisible, lastMesh);
    }
}

void EnemyGueldMan::executeDisappear()
{
    f32 sin;
    f32 cos;
    f32 x;
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time >= duration) {
        mStateMachine.change(cState_Hide);
        return;
    }
    s32 framesLeft = duration - ((s32)time + 1);
    if (framesLeft <= 1) framesLeft = 1;
    mTimer.mTime = (s32)time + 1;
    f32 speed = mSpeed;
    mSpeed = speed + (0.0f - speed) * (1.0f / (f32)framesLeft);
    sinCos(&sin, &cos, mMoveAngle);
    mVelocity.x = mSpeed * sin;
    mVelocity.z = mSpeed * cos;
    if (!mSandDiver.mTouchesSand) {
        mReturnsToLastPosition = true;
        mSpeed = 0.0f;
    }
    if (mSandDiver.unk72 == 0) {
        mBlockedTimer.mDuration = 0x1E;
        mBlockedTimer.mRate = 0.033333335f;
        mBlockedTimer.mTime = 0;
        return;
    }
    u32 blockedTime = mBlockedTimer.mTime;
    if (blockedTime < mBlockedTimer.mDuration) {
        mBlockedTimer.mTime = (s32)blockedTime + 1;
    } else {
        mReturnsToLastPosition = true;
        mSpeed = 0.0f;
    }
}

f32 EnemyGueldMan::getDamageRate(HitInfo* hit)
{
    return (u8)mStateMachine.mState == cState_RunAway ? 0.0f : 1.0f;
}

void EnemyGueldMan::enterAppear()
{
    sead::Vector3f toPlayer;
    f32 x;
    mEnemyFlags &= ~0x84;
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
    mEnemyFlags |= 3;
    changeAnim(0, -1, 0);
    playMaterialAnim(0, 0);
    mSandDiver.useNormalContacts();
    mSandDiver.dive(0x1E, 1.0f);
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer.y = 0.0f;
    toPlayer.normalize();
    mMoveAngle = angleOf(toPlayer);
    setModelVisible(true);
    playSE(sead::SafeString("SE_GueldMan_APPEAR"), NULL);
    mLastPosition = mPosition;
}

void EnemyGueldMan::executeSandUpStop()
{

}

void EnemyGueldMan::enterRunAway()
{
    mEnemyFlags |= 0x84;
    disableAttack();
    changeAnim(4, -1, 0);
    setModelVisible(false);
    mLastPosition = mPosition;
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
}

void EnemyGueldMan::enterReaction()
{
    if (mLife > 0) {
        playSE(sead::SafeString("SE_GueldMan_V_DAMAGE"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_GueldMan_V_DIE"), NULL);
}

void EnemyGueldMan::enterDisappear()
{
    f32 x;
    mEnemyFlags &= ~0x84;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
    playAnim(0, -1, 0);
    mSandDiver.dive(0x1E, 2.5f);
    playSE(sead::SafeString("SE_GueldMan_DISAPPEAR"), NULL);
}

void EnemyGueldMan::exitSandUpStop(s32 next)
{
    mEnemyFlags |= 0x100;
}

void EnemyGueldMan::enterSandUpStop()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~0x84;
    mTimer.mDuration = 0x14;
    mTimer.mRate = 0.05f;
    mTimer.mTime = 0;
    changeAnim(3, -1, 0);
    setModelVisible(false);
}

void EnemyGueldMan::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(1, -1, 0);
}

EnemyReactionKind EnemyGueldMan::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind result = reaction;
    if ((u8)mStateMachine.mState == cState_RunAway) {
        s32 kind = (u8)result;
        if ((kind == 0x1E || (u32)(kind - 0xE) <= 3) && getAnim() != 6) {
            playAnim(6, -1, 0);
            playSE(sead::SafeString("SE_GueldMan_V_DAMAGE"), NULL);
            if (mRupeeNum > 0) {
                spawnRupee(&mPosition, 0, 1, (sead::Vector3f*)&sead::Vector3f::zero, -1);
                mRupeeNum--;
            }
        }
        result = cRT_None;
    }
    return result;
}

bool EnemyGueldMan::onCollide(ContactInfo* contact)
{
    sead::Vector3f normal;
    s32 result;
    f32 x;
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x1F) == 6 && (attribute & 0x7E0) == 0x1E0) {
        result = 0;
    } else {
        s32 isSolid = EnemyBase::onCollide(contact);
        if (isSolid != 0) {
            f32 y = contact->mNormal.y;
            f32 z = contact->mNormal.z;
            normal.x = contact->mNormal.x;
            normal.y = y;
            normal.z = z;
            if ((u8)mStateMachine.mState == cState_RunAway) {
                f32 normalY = normal.y;
                if (normalY < 0.65f) {
                    f32 approach = mVelocity.x * normal.x + mVelocity.y * normalY + mVelocity.z * z;
                    if (approach < 0.0f) {
                        mVelocity.setMulAdd(-approach, normal, mVelocity);
                        mVelocity.y = 0.0f;
                        f32 velocityX = mVelocity.x;
                        f32 velocityZ = mVelocity.z;
                        f32 speed = mSpeed;
                        f32 length = __builtin_sqrtf(velocityX * velocityX + 0.0f * 0.0f + velocityZ * velocityZ);
                        if (!(length > 0.0f)) {
                            if (speed != 0.0f) {
                                mVelocity.setMul(normal, speed);
                                rotateY(&mVelocity, 0x40000000);
                            }
                        } else {
                            f32 scale = speed / length;
                            mVelocity.x = velocityX * scale;
                            mVelocity.y = 0.0f * scale;
                            mVelocity.z = velocityZ * scale;
                        }
                        s32 angle = angleOf(mVelocity);
                        mAngle = angle;
                        mHasTouchedWall = true;
                        mMoveAngle = angle;
                    }
                }
            }
        }
        result = isSolid;
    }
    return result;
}

void EnemyGueldMan::calc()
{
    sead::Vector3f vector;
    s32 effect[2];
    f32 x;
    f32 y;
    f32 z;
    bool isActive = updateDamage();
    if (!isActive) return;
    s8 state = mStateMachine.mState;
    if (state != 8 && state != 9 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    mSandDiver.update();
    s32 isAboveSand = mSandDiver.mState >= cSandDiverState_Above ? 1 : 0;
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = isAboveSand != 0 ? enemyFlags | 16 : enemyFlags & ~16;
    s8 state2 = mStateMachine.mState;
    s32 v13 = state2;
    s32 v14 = 2;
    if (v13 != v14) {
        v13 = state2;
        v14 = 3;
    }
    xlink::EventELink* event = mAppearEffect.mEvent;
    if (v13 == v14) {
        if (!event) {
            xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
            if (!effects) {
                mAppearEffect.mId = 0;
                goto L5A;
            }
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Appear");
            mAppearEffect = (*(xlink::HandleELink*)effect);
            if (!mAppearEffect.mEvent) goto L5A;
        }
        y = mPosition.y;
        z = mPosition.z;
        vector.x = mPosition.x;
        vector.y = y;
        vector.z = z;
        vector.y = y + mSandDiver.mDepth;
        xlink::EventELink* event2 = mAppearEffect.mEvent;
        if (event2 && event2->mId == mAppearEffect.mId) event2->setPosition(&vector);
        setEffectHeight(mSandDiver.mDepth);
    } else if (event) {
        if (event->mId == mAppearEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
        mAppearEffect.mEvent = NULL;
        mAppearEffect.mId = 0;
    }
L5A:;
    f32 targetOffsetZ = mSandDiver.mDepth * -0.5f;
    f32 offsetZ = mBodyOffset.z;
    f32 x28 = mBodyOffset.x;
    f32 y2 = mBodyOffset.y;
    mBodyOffset.x = x28;
    mBodyOffset.y = y2;
    f32 newOffsetZ = offsetZ + (targetOffsetZ - offsetZ) * 0.2f;
    mBodyOffset.z = newOffsetZ;
    mAttackOffset.x = x28;
    mAttackOffset.y = y2;
    mAttackOffset.z = newOffsetZ;
    f32 gravity = getGravity();
    f32 speedY = mVelocity.y - gravity;
    f32 minSpeedY = -getMaxFallSpeed();
    if (speedY < minSpeedY) speedY = minSpeedY;
    mVelocity.y = speedY;
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    mSandDiver.collide(&mVelocity);
    updateModel(NULL, 0);
}

void EnemyGueldMan::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyGueldMan::executeFall()
{
    sead::Vector3f toPlayer;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer.y = 0.0f;
    toPlayer.normalize();
    s32 playerAngle = angleOf(toPlayer);
    chaseRate(&mAngle, playerAngle + (s32)(s32)0x80000000, 0, sEnemyGueldManFallTurnMax, 0.1f);
    mMoveAngle = mAngle;
    applyGravity(&mVelocity.y, true, getGravity());
    if (isOnGround()) mStateMachine.change(cState_RunAway);
}

void EnemyGueldMan::executeHide()
{
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else if (isPlayerInRange(8.0f, mSandDiver.mDepth) && !mSandDiver.mTouchesSandPillar) {
        mStateMachine.change(cState_Appear);
    }
}

void EnemyGueldMan::executeIdle()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Appear);
}

void EnemyGueldMan::executeMove()
{
    f32 sin;
    s32 cos[2];
    f32 x;
    isPlayerInRange(9.0f, mSandDiver.mDepth);
    s32 framesLeft = mTimer.mDuration - mTimer.mTime;
    if (framesLeft <= 1) framesLeft = 1;
    f32 speed = mSpeed;
    mSpeed = speed + (0.06f - speed) * (1.0f / (f32)framesLeft);
    sinCos(&sin, (f32*)cos, mMoveAngle);
    mVelocity.x = mSpeed * sin;
    mVelocity.z = mSpeed * field<f32>(cos, 0x0);
    applyGravity(&mVelocity.y, true, getGravity());
    u32 time = mTimer.mTime;
    if (time >= mTimer.mDuration) {
        mStateMachine.change(cState_Disappear);
        return;
    }
    mTimer.mTime = (s32)time + 1;
    if (mSandDiver.mTouchesSand) {
        if (mSandDiver.unk72 == 0) {
            mBlockedTimer.mDuration = 0x1E;
            mBlockedTimer.mRate = 0.033333335f;
            mBlockedTimer.mTime = 0;
        } else {
            u32 blockedTime = mBlockedTimer.mTime;
            if (mBlockedTimer.mDuration <= blockedTime) goto L40;
            mBlockedTimer.mTime = (s32)blockedTime + 1;
        }
        playSE2(sead::SafeString("SE_GueldMan_MOVE"), NULL);
        return;
    }
L40:;
    mReturnsToLastPosition = true;
    mSpeed = 0.0f;
    mStateMachine.change(cState_Disappear);
}

EnemyGueldMan::EnemyGueldMan(ActorParam* param)
    : EnemyBase(param, &sEnemyGueldManParam), mSandDiver(this, &mPosition, true, 2.5f, 0.5f)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mBlockedTimer.mTime = 0;
    mBlockedTimer.mDuration = 0;
    mBlockedTimer.mRate = 1.0f;
    mSpeed = 0.0f;
    mMoveAngle = param->mAngleY;
    unk97C = *&sead::Vector3f::zero;
    mAppearEffect.mEvent = NULL;
    unk9A8 = 0;
    copy<2>((void*)mCollideDelegate.mFunction, (void*)data_006968FC);
    mCollideDelegate.mOwner = this;
    mRupeeNum = 0xA;
    mHasTouchedWall = false;
    mReturnsToLastPosition = false;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyGueldManAnimNames[i]);
    }
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyGueldManMaterialAnimNames[0]);
    startMaterialAnim();
    mNormalBodyOffset = mBodyOffset;
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &EnemyGueldMan::enterIdle, &EnemyGueldMan::executeIdle, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyGueldMan::enterHide, &EnemyGueldMan::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyGueldMan::enterAppear, &EnemyGueldMan::executeAppear, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &EnemyGueldMan::enterDisappear, &EnemyGueldMan::executeDisappear, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyGueldMan::enterMove, &EnemyGueldMan::executeMove, NULL);
    mStateMachine.registerState(cState_SandUpStop, "cState_SandUpStop", &EnemyGueldMan::enterSandUpStop, &EnemyGueldMan::executeSandUpStop, &EnemyGueldMan::exitSandUpStop);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyGueldMan::enterFall, &EnemyGueldMan::executeFall, NULL);
    mStateMachine.registerState(cState_RunAway, "cState_RunAway", &EnemyGueldMan::enterRunAway, &EnemyGueldMan::executeRunAway, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyGueldMan::enterReaction, &EnemyGueldMan::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyGueldMan::enterDie, &EnemyGueldMan::executeDie, NULL);
    if (mFlagNums[0] == 0) {
        mStateMachine.change(cState_Hide);
    } else if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        mStateMachine.change(cState_Idle);
    }
    mEnemyFlags |= 0x8000;
    setDieKnockBack(2, -1, 0, 0.2f, 0.02f, 0x1E, false, 0x7FFF);
    mStunAnim = 7;
    mStunSwing = 0;
    mFloatsWhileStunned = false;
    setExtraSphere(&sEnemyGueldManExtraOffset, 0, 0.5f);
    mSandDiver.mIsLiftedOnSandPillar = true;
    mSandDiver.mLiftDuration = 0x3C;
    mSandDiver.mWallRadius = 0.5f;
    f32 wallOffsetX = sEnemyGueldManExtraOffset.x;
    f32 wallOffsetY = sEnemyGueldManExtraOffset.y;
    mSandDiver.mWallOffset.z = sEnemyGueldManExtraOffset.z;
    mSandDiver.mWallOffset.x = wallOffsetX;
    mSandDiver.mWallOffset.y = wallOffsetY;
}

EnemyGueldMan::~EnemyGueldMan()
{

}
