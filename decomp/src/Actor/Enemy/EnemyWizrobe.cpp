#include "Actor/Enemy/EnemyWizrobe.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShotKind.hpp"
#include "Actor/Enemy/EnemyWizrobeType.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "Types.hpp"

void EnemyWizrobe::disableContact()
{
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~32;
    disableAttack();
    mEnemyFlags &= ~128;
}

void EnemyWizrobe::executeStart()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    f32 x;
    vector = *&sead::Vector3f::zero;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    mAngle = getAngle(toPlayer.x, toPlayer.z);
    mShadowScale = mAlpha;
    f32 alpha = mAlpha;
    f32 newAlpha = alpha + (1.0f - alpha) * 0.1f;
    mAlpha = newAlpha;
    if (newAlpha > 0.9f) {
        mModelScale.x = 1.0f;
        mModelScale.y = 1.0f;
        mModelScale.z = 1.0f;
        mAlpha = 1.0f;
        enableContact();
        if (isSphereInView(sWorldRenderer, &mPosition, 1.0f)) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 heightDiff = playerPosition->y - mPosition.y;
            if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
            if (heightDiff < 6.0f) {
                mStateMachine.change(cState_Attack);
                return;
            }
        }
        mStateMachine.change(cState_DisAppear);
    }
}

void EnemyWizrobe::executeAttack()
{
    s32 b7c[26];
    if (!mHasShot) {
        copy<3>(b7c, (void*)&sead::Vector3f::zero);
        if (isAnimFrame(30.0f)) {
            s32 shotKind = 2;
            s32 actorId = getActorId();
            if (actorId == cActorId_EnemyWizrobeIce) shotKind = 3;
            ((sead::Vector3f*)((s32)b7c + 0x4C))->setSub(*Actor::getPlayerPosition(), mPosition);
            f32 x8 = field<f32>(b7c, 0x4C);
            f32 x9 = field<f32>(b7c, 0x54);
            s32 pitch = -getAngle(field<f32>(b7c, 0x50), __builtin_sqrtf(x8 * x8 + x9 * x9));
            s32 chestJoint = mModel->findJoint("chest");
            nn::math::MTX34Copy((sead::Matrix34f*)((s32)b7c + 0xC), &mModel->mSkeletonState->mMatrices[chestJoint]);
            field<s32>(b7c, 0x58) = field<s32>(b7c, 0x18);
            field<s32>(b7c, 0x5C) = field<s32>(b7c, 0x28);
            field<s32>(b7c, 0x60) = field<s32>(b7c, 0x38);
            field<f32>(b7c, 0x0) = 0.0f;
            field<f32>(b7c, 0x4) = 0.0f;
            field<f32>(b7c, 0x8) = 0.0f;
            copy<3>(b7c, (void*)&sEnemyWizrobeShotOffset);
            rotateY((sead::Vector3f*)b7c, mAngle);
            ((sead::Vector3f*)((s32)b7c + 0x58))->setAdd(*(sead::Vector3f*)((s32)b7c + 0x58), *(sead::Vector3f*)b7c);
            field<s32>(b7c, 0x64) = mId;
            createEnemyShot((sead::Vector3f*)((s32)b7c + 0x58), mAngle, (s32*)((s32)b7c + 0x64), (EnemyShotKind)shotKind, pitch);
            mHasShot = true;
        }
    }
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyWizrobe::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateMaterialAnim(1);
    }
}

void EnemyWizrobe::enterDie()
{
    f32 x;
    mModelScale.x = 1.0f;
    mModelScale.y = 1.0f;
    mModelScale.z = 1.0f;
    mAlpha = 1.0f;
    die(-1);
}

void EnemyWizrobe::enterStop()
{
    f32 x;
    disableContact();
    mStopTimer.mDuration = 0x1E;
    mStopTimer.mRate = 0.033333335f;
    mStopTimer.mTime = 0;
    unk8E4 = 0.01f;
    mAlpha = 0.0f;
    mModelScale.x = 0.01f;
    mModelScale.y = 0.01f;
    mModelScale.z = 0.01f;
}

void EnemyWizrobe::enterWait()
{
    mWaitTimer.mDuration = 2;
    mWaitTimer.mRate = 0.5f;
    mWaitTimer.mTime = 0;
    playAnim(7, -1, 0);
}

void EnemyWizrobe::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Stop) return;
    mStateMachine.change(mLife <= 0 ? 6 : 4);
}

void EnemyWizrobe::executeDisAppear()
{
    mShadowScale = mAlpha;
    f32 alpha = mAlpha;
    f32 newAlpha = alpha + -alpha * 0.1f;
    mAlpha = newAlpha;
    if (newAlpha < 0.1f) {
        mEnemyFlags &= ~3;
        mParts.showShadows(false);
        mStateMachine.change(cState_Stop);
    }
}

void EnemyWizrobe::enterStart()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    f32 x;
    vector = *&sead::Vector3f::zero;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    mAngle = getAngle(toPlayer.x, toPlayer.z);
    enableContact();
    disableContact();
    unk8E4 = 1.0f;
    mModelScale.x = 1.0f;
    mModelScale.y = 1.0f;
    mModelScale.z = 1.0f;
    playAnim(0, -1, 0);
    playSE(sead::SafeString("SE_Wizrobe_APEAR"), NULL);
}

f32 EnemyWizrobe::getDamageRate(HitInfo* hit)
{
    return (u8)mStateMachine.mState == cState_Stop ? 0.0f : 1.0f;
}

void EnemyWizrobe::enterAttack()
{
    unk8E4 = 1.0f;
    mAlpha = 1.0f;
    mHasShot = false;
    playAnim(1, -1, 0);
}

void EnemyWizrobe::enterDisAppear()
{
    disableContact();
    playAnim(4, -1, 0);
}

EnemyReactionKind EnemyWizrobe::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind v;
    if (reaction == cRT_AttackBack) {
        v = cRT_None;
    } else {
        v = reaction;
        mStatus |= 128;
    }
    return v;
}

void EnemyWizrobe::enableContact()
{
    mEnemyFlags |= 0x27;
    mParts.enableAttacks(1);
    enableAttack();
    mEnemyFlags |= 0x82;
    mParts.showShadows(true);
}

void EnemyWizrobe::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 0 && state != 4 && state != 5 && state != 6 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    mModel->mAlpha = mAlpha;
    move();
    if ((u8)mStateMachine.mState != cState_Stop) updateCollision();
    updateModel(NULL, 0);
}

void EnemyWizrobe::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyWizrobe::executeStop()
{
    f32 x;
    if (!mWaitsForFlag || isFlagOn(0)) {
        u32 time = mStopTimer.mTime;
        if (time >= mStopTimer.mDuration) {
            s32 rail = mRail;
            if (rail >= 0) {
                MapMgr* sMapMgr2 = sMapMgr;
                if ((sMapMgr2->hasRails() ^ 1) == 0) {
                    sead::PtrArrayImpl* rails = sMapMgr2->getRails();
                    if ((u32)rails->mPtrNum > (u32)rail) {
                        void* railData = rails->mPtrs[rail];
                        if (railData) {
                            sead::Random* random = getRandom();
                            u32 pointIndex = random->getU32(field<s32>(railData, 0x20));
                            s32 i = 0;
                            while (mRailPoint == (s32)pointIndex) {
                                sead::Random* random2 = getRandom();
                                pointIndex = random2->getU32(field<s32>(railData, 0x20));
                                i++;
                                if (i >= 0xA) break;
                            }
                            mRailPoint = pointIndex;
                            s32 points = field<s32>(railData, 0x28);
                            if (points != 0 && (u32)field<s32>(railData, 0x20) > pointIndex) {
                                s32 point = field<s32>(points, pointIndex * 4);
                                if (point != 0) {
                                    mStateMachine.change(cState_Start);
                                    copy<3>(&mPrevPosition, (void*)(point + 0x18));
                                    copy<3>(&mPosition, (void*)(point + 0x18));
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            f32 x5 = mStartPosition.x;
            f32 y = mStartPosition.y;
            f32 z = mStartPosition.z;
            mPrevPosition.x = x5;
            mPrevPosition.y = y;
            mPrevPosition.z = z;
            mPosition.x = x5;
            mPosition.y = y;
            mPosition.z = z;
            mStateMachine.change(cState_Start);
            return;
        }
        mStopTimer.mTime = (s32)time + 1;
    }
}

void EnemyWizrobe::executeWait()
{
    if (isAnimFrame(getAnimFrameMax())) {
        u32 time = mWaitTimer.mTime;
        if (mWaitTimer.mDuration > time) {
            mWaitTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_DisAppear);
        }
    }
}

EnemyWizrobe::EnemyWizrobe(ActorParam* param)
    : EnemyWizrobeType(param, &sEnemyWizrobeParam)
{
    mStateMachine.mOwner = NULL;
    mAlpha = 0.0f;
    unk8E4 = 0.0f;
    unk8E8 = 0;
    mStopTimer.mTime = 0;
    mStopTimer.mDuration = 0;
    mStopTimer.mRate = 1.0f;
    mWaitTimer.mTime = 0;
    mWaitTimer.mDuration = 0;
    mWaitTimer.mRate = 1.0f;
    mRail = -1;
    mRailPoint = -1;
    s32 waitsForFlag = param->mFlagNums[0];
    if (waitsForFlag != 0) waitsForFlag = 1;
    mWaitsForFlag = waitsForFlag;
    mHasShot = false;
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyWizrobeFireAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &EnemyWizrobe::enterStop, &EnemyWizrobe::executeStop, NULL);
    mStateMachine.registerState(cState_Start, "cState_Start", &EnemyWizrobe::enterStart, &EnemyWizrobe::executeStart, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyWizrobe::enterAttack, &EnemyWizrobe::executeAttack, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyWizrobe::enterWait, &EnemyWizrobe::executeWait, NULL);
    mStateMachine.registerState(cState_DisAppear, "cState_DisAppear", &EnemyWizrobe::enterDisAppear, &EnemyWizrobe::executeDisAppear, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyWizrobe::enterReaction, &EnemyWizrobe::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyWizrobe::enterDie, &EnemyWizrobe::executeDie, NULL);
    mStunAnim = 6;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(2, -1, 0x7FFF);
    setDieKnockBack(3, -1, -1, -1.0f, -1.0f, -1, false, 0x7FFF);
    mEnemyFlags |= 0x8000;
    setLaunchAnim(5, -1);
    setFaintKnockBackRate(0.0f);
    setMoveKind(1);
    disablePush();
    mRail = param->mRails[0];
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyWizrobeIce) {
        createMaterialAnim(1);
        addMaterialAnim(0, "Wizrobe");
        startMaterialAnim();
        playMaterialAnim(0, 0);
        setMaterialAnimFrame(1.0f);
    }
    mStateMachine.change(cState_Stop);
}
