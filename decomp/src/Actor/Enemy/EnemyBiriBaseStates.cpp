#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyBiriBase::executeAfter()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyGigabari && !mIsFocused) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            vector.setSub(*sPlayerMgr2->mPlayerPosition, mPosition);
            toPlayer = vector;
            mTargetMoveAngle = angleOf(toPlayer);
        }
        chase(&mMoveAngle, mTargetMoveAngle, 0xB60B60);
        setVelocity(mMoveAngle, 0.01f);
        mAngle = mMoveAngle;
    }
    if (getAnim() != 3 || isAnimEnd()) {
        s32 nextState = mIsFocused;
        if (nextState != 0) nextState = 0xA;
        mStateMachine.change(nextState);
    }
}

void EnemyBiriBase::executeCheck()
{
    mPosition = mStartPosition;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mLinks[0], 0);
    if (actorBase) {
        TagHolocaustChecker* tagHolocaustChecker = sead::DynamicCast<TagHolocaustChecker>(actorBase);
        if (tagHolocaustChecker) {
            s32 v = tagHolocaustChecker->mEnemies.mCount - tagHolocaustChecker->mAllowedEnemyNum;
            if (v != mRemainingNum) mRemainingNum = v;
            if (tagHolocaustChecker->mEnemies.mCount - tagHolocaustChecker->mAllowedEnemyNum > 1) return;
        }
    }
    mEnemyFlags |= 0x2000;
}

void EnemyBiriBase::executeReady()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyGigabari && !mIsFocused) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            vector.setSub(*sPlayerMgr2->mPlayerPosition, mPosition);
            toPlayer = vector;
            mTargetMoveAngle = angleOf(toPlayer);
        }
        chase(&mMoveAngle, mTargetMoveAngle, 0xB60B60);
        setVelocity(mMoveAngle, 0.01f);
        mAngle = mMoveAngle;
    }
    if (isAnimEnd()) mStateMachine.change(cState_Spark);
}

void EnemyBiriBase::executeSpark()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyGigabari && !mIsFocused) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            vector.setSub(*sPlayerMgr2->mPlayerPosition, mPosition);
            toPlayer = vector;
            mTargetMoveAngle = angleOf(toPlayer);
        }
        chase(&mMoveAngle, mTargetMoveAngle, 0xB60B60);
        setVelocity(mMoveAngle, 0.01f);
        mAngle = mMoveAngle;
    }
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_After);
    }
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_EnemyGigabari) {
        playSE2(sead::SafeString("SE_Gigabari_ELEC"), NULL);
        return;
    }
    s32 actorId3 = getActorId();
    if (actorId3 != cActorId_EnemyBari) {
        s32 actorId4 = getActorId();
        if (actorId4 != cActorId_EnemyKatabari) {
            playSE2(sead::SafeString("SE_Biri_ELEC"), NULL);
            return;
        }
    }
    playSE2(sead::SafeString("SE_Bari_ELEC"), NULL);
}

void EnemyBiriBase::executeAppear()
{
    sead::Vector3f vector2;
    sead::Vector3f change;
    sead::Vector3f difference;
    sead::Vector3f targetVelocity;
    sead::Vector3f vector;
    if (isOnWall()) mVelocity.setMul(mVelocity, 0.8f);
    if (!isAnimEnd()) {
        s32 framesLeft = mAppearTimer.mDuration - mAppearTimer.mTime;
        if (framesLeft <= 1) framesLeft = 1;
        targetVelocity = mAppearVelocity;
        vector.setSub(targetVelocity, mVelocity);
        difference = vector;
        vector2.setMul(difference, 1.0f / (f32)framesLeft);
        change = vector2;
        mVelocity.setAdd(mVelocity, change);
    } else {
        mEnemyFlags |= 32;
        mStateMachine.change(cState_Walk);
    }
    u32 time = mAppearTimer.mTime;
    if (time < mAppearTimer.mDuration) mAppearTimer.mTime = (s32)time + 1;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyBiri) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyKatabiri) return;
    }
    playSE2(sead::SafeString("SE_Biri_ELEC"), NULL);
}

void EnemyBiriBase::executeAppear2()
{
    if (isAnimEnd()) mStateMachine.change(cState_Spark);
}

void EnemyBiriBase::enterDie()
{
    die(-1);
}
