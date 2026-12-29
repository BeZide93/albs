#include "Actor/Enemy/EnemyGapuraStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGapura.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Math/DirectionVector.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/RandomSelector.hpp"
#include "Math/RandomSpread.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyGapura::executeRotate()
{
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    easeOutAngle->mValue = stepEaseOut(&easeOutAngle->mProgress, easeOutAngle->mFrom, easeOutAngle->mTo, easeOutAngle->mStep);
    mAngle = mEaseOutAngle->getAngle();
    if (isAnimEnd()) mStateMachine.change(mNextState);
}

void EnemyGapura::executeWalkEd()
{
    if (isAnimEnd()) {
        s32 nextState = mNextState;
        if (nextState == 7) {
            mStateMachine.change(cState_RotateSt);
            mNextState = 4;
            return;
        }
        mStateMachine.change(nextState);
    }
}

void EnemyGapura::executeWalkMd()
{
    sead::Vector3f newVelocity2;
    sead::Vector3f scaled2;
    sead::Vector3f vector;
    sead::Vector3f newVelocity;
    sead::Vector3f scaled;
    s32 newDirection;
    f32 x;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
    if (!mIsApproachingPlayer) {
        mBlockedDirections.mSpeed = 0.12f;
    } else {
        mBlockedDirections.mSpeed = 0.17999999f;
    }
    if (!mBlockedDirections.update(&mPosition, &mVelocity)) {
        if (!mHasHitActor) {
            mBlockedDirections.getLastMove(&vector);
            approach(&mAngle, angleOf(vector), 0.3f);
        } else {
            mDirectionSelector->clear();
            for (s32 i = 0; i < 4; i++) {
                s32 candidate = (s8)((i << 1) + 1);
                vector.x = 0.0f;
                mBlockedDirections.isBlocked(candidate, (s32*)&vector);
                if (mDirection != i && bits(vector.x) == 0) mDirectionSelector->add(candidate, 1.0f);
            }
            if (mDirectionSelector->mNum <= 0) {
                sead::Random* random = getRandom();
                newDirection = mBlockedDirections.chooseDirection(mDirection, random);
            } else {
                sead::Random* random2 = getRandom();
                newDirection = mDirectionSelector->select(random2);
            }
            mDirection = newDirection;
            mHasHitActor = false;
            f32 velocityX = mVelocity.x;
            s8 direction = mDirection;
            f32 velocityZ = mVelocity.z;
            vector.x = 0.0f;
            vector.y = 0.0f;
            vector.z = 0.0f;
            getDirectionVector(direction, &vector);
            scaled.setMul(vector, __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ));
            newVelocity = scaled;
            copyXZ(&mVelocity, &newVelocity);
        }
    } else {
        sead::Random* random3 = getRandom();
        s32 freeDirection = mBlockedDirections.chooseDirection(mDirection, random3);
        mDirection = freeDirection;
        mHasHitActor = false;
        f32 velocityX2 = mVelocity.x;
        f32 velocityZ2 = mVelocity.z;
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        getDirectionVector(freeDirection, &vector);
        scaled2.setMul(vector, __builtin_sqrtf(velocityX2 * velocityX2 + velocityZ2 * velocityZ2));
        newVelocity2 = scaled2;
        copyXZ(&mVelocity, &newVelocity2);
    }
    if (mTimer.mTime < mTimer.mDuration) {
        if (isAnimEnd()) {
            if (!canAttackPlayer()) {
                playAnim(2, 4, 0);
                return;
            }
            vector.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
            mTargetAngle = angleOf(vector);
            mNextState = 7;
            mStateMachine.change(cState_WalkEd);
        }
    } else {
        mNextState = 3;
        mStateMachine.change(cState_WalkEd);
    }
}

void EnemyGapura::executeWalkSt()
{
    if (isAnimEnd()) mStateMachine.change(cState_WalkMd);
}

void EnemyGapura::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyGapura::enterWait()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    mEnemyFlags |= 128;
    if (!mIsFirstWait) {
        mTimer.mDuration = 0x64;
        mTimer.mRate = 0.01f;
        mTimer.mTime = 0;
    } else {
        s32 duration = toInt(getRandomSpread(getRandom(), 30.0f)) + 0x64;
        mTimer.mDuration = duration;
        if (duration == 0) {
            mTimer.mRate = 0.0f;
        } else {
            mTimer.mRate = 1.0f / (f32)(u32)duration;
        }
        mTimer.mTime = 0;
        mIsFirstWait = false;
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
}

void EnemyGapura::executeReaction()
{
    EnemyReaction* reaction = mReaction;
    if ((u8)reaction->mStateMachine.mState == cState_WalkSt) {
        if (mLife > 0) {
            if ((u8)reaction->mStateMachine.mPrevState == cState_Wait) {
                s8 prevState = mStateMachine.mPrevState;
                if (prevState == 5) {
                    mStateMachine.change(cState_AttackPlayerEd);
                    return;
                }
                if (prevState == 0 || prevState == 1) {
                    mStateMachine.change(cState_WalkMd);
                    return;
                }
            }
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyGapura::executeRotateSt()
{
    if (isAnimEnd()) mStateMachine.change(cState_Rotate);
}

void EnemyGapura::enterRotate()
{
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    s32 targetAngle = mTargetAngle;
    easeOutAngle->mStartAngle = mAngle;
    easeOutAngle->mEndAngle = targetAngle;
    easeOutAngle->mFrom = 0.0f;
    easeOutAngle->mTo = 1.0f;
    easeOutAngle->mStep = 0.041666668f;
    easeOutAngle->mValue = 0.0f;
    easeOutAngle->mProgress = 0.0f;
    if (!mTurnsRight) {
        playAnim(0xB, 0, 0);
        return;
    }
    playAnim(0xD, 0, 0);
}

void EnemyGapura::enterWalkEd()
{
    f32 animFrameMax;
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    if (getAnimFrame() > 1.0f) {
        animFrameMax = getAnimFrame();
    } else {
        animFrameMax = getAnimFrameMax();
    }
    playAnim(3, 1, 0);
    setAnimFrame(animFrameMax + 1.0f);
}

void EnemyGapura::enterWalkMd()
{
    sead::Vector3f directionVector2;
    sead::Vector3f newVelocity2;
    sead::Vector3f scaled2;
    sead::Vector3f directionVector;
    sead::Vector3f newVelocity;
    sead::Vector3f scaled;
    f32 x;
    mEnemyFlags |= 128;
    s8 direction = mDirection;
    if (!mIsApproachingPlayer) {
        directionVector.x = 0.0f;
        directionVector.y = 0.0f;
        directionVector.z = 0.0f;
        getDirectionVector(direction, &directionVector);
        scaled.setMul(directionVector, 0.08f);
        newVelocity = scaled;
        copyXZ(&mVelocity, &newVelocity);
    } else {
        directionVector2.x = 0.0f;
        directionVector2.y = 0.0f;
        directionVector2.z = 0.0f;
        getDirectionVector(direction, &directionVector2);
        scaled2.setMul(directionVector2, 0.12f);
        newVelocity2 = scaled2;
        copyXZ(&mVelocity, &newVelocity2);
    }
    playAnim(2, 0, 0);
    mTimer.mDuration = 0x78;
    mTimer.mRate = 0.008333334f;
    mTimer.mTime = 0;
}

void EnemyGapura::enterWalkSt()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(1, 0, 0);
}

void EnemyGapura::enterReaction()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if (mLife > 0) {
        playSE(sead::SafeString("SE_Gapura_V_DAMAGE"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Gapura_V_DIE"), NULL);
}

void EnemyGapura::enterRotateSt()
{
    s32 diffPlus;
    s32 diffMinus[2];
    s32 angle = mAngle;
    s32 targetAngle = mTargetAngle;
    diffPlus = angle - targetAngle + 0x15555555;
    s32 distancePlus = absAngle(&diffPlus);
    field<s32>(diffMinus, 0x0) = angle - targetAngle + (s32)(s32)0xEAAAAAAB;
    if ((u32)distancePlus >= (u32)absAngle((s32*)diffMinus)) {
        mTurnsRight = true;
        playAnim(0xC, 0, 0);
        return;
    }
    mTurnsRight = false;
    playAnim(0xA, 0, 0);
}

void EnemyGapura::executeAttackPlayerEd()
{
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyGapura::executeAttackPlayerMd()
{
    f32 x;
    f32 value = mEaseOutAngle->mValue;
    mAttackSpeed = value;
    makeVector(&mVelocity, mAngle, value);
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    easeOutAngle->mValue = stepEaseOut(&easeOutAngle->mProgress, easeOutAngle->mFrom, easeOutAngle->mTo, easeOutAngle->mStep);
    if (bits(mEaseOutAngle->mProgress) == 0x3F800000 || isAnimEnd()) {
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
        mStateMachine.change(cState_AttackPlayerEd);
    }
}

void EnemyGapura::executeAttackPlayerSt()
{
    if (isAnimEnd()) mStateMachine.change(cState_AttackPlayerMd);
}

void EnemyGapura::enterAttackPlayerEd()
{
    f32 animFrameMax;
    mAttack->mAttr.mDamageKind = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    if (getAnimFrame() > 1.0f) {
        animFrameMax = getAnimFrame();
    } else {
        animFrameMax = getAnimFrameMax();
    }
    f32 frame = animFrameMax;
    if ((u8)mStateMachine.mPrevState == cState_Reaction) frame = getAnimFrameMax();
    if ((u32)mAngle >= (u32)(s32)(s32)0x80000000) {
        playAnim(6, 1, 0);
    } else {
        playAnim(9, 1, 0);
    }
    setAnimFrame(frame + 1.0f);
}

void EnemyGapura::enterAttackPlayerMd()
{
    playSE(sead::SafeString("SE_Gapura_ATTACK"), NULL);
    mAttackSpeed = 0.22f;
    makeVector(&mVelocity, mAngle, 0.22f);
    if ((u32)mAngle >= (u32)(s32)(s32)0x80000000) {
        playAnim(5, 0, 0);
    } else {
        playAnim(8, 0, 0);
    }
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    f32 attackSpeed = mAttackSpeed;
    easeOutAngle->mFrom = attackSpeed;
    easeOutAngle->mTo = 0.001f;
    easeOutAngle->mStep = 0.025f;
    easeOutAngle->mValue = attackSpeed;
    easeOutAngle->mProgress = 0.0f;
}

void EnemyGapura::enterAttackPlayerSt()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 1;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    if ((u32)mAngle >= (u32)(s32)(s32)0x80000000) {
        playAnim(4, 0, 0);
    } else {
        playAnim(7, 0, 0);
    }
    mAttackWaitTimer.mTime = 0;
}
