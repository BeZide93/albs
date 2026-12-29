#include "Actor/Boss/EnemyKnuckleMasterStates.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyKnuckleMaster.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemyKnuckleMaster::exitAppear(s32 next)
{
    ActorModel* model = mModel;
    if (model) {
        model->mAlpha = 1.0f;
        mEnemyFlags |= 1;
    }
    mStateValue = 0.0f;
}

void EnemyKnuckleMaster::enterAppear()
{
    sead::Vector3f fromCenter;
    f32 cosine;
    s32 sine[3];
    sead::Vector3f offset;
    sead::Vector3f center;
    sead::Vector3f shadowPosition;
    f32 x;
    f32 x5;
    f32 y;
    f32 z;
    mCodeMask = 0xD9F;
    mEnemyFlags = (mEnemyFlags | 4) & ~128 | 0x31;
    mModel->mAlpha = 0.0f;
    changeAnim(0, -1, 0);
    mEnemyFlags |= 2;
    mFollowRate = 0.05f;
    mMaxFollowSpeed = 0.0f;
    mGravity = 0.05f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) {
        x5 = mStartPosition.x;
        y = mStartPosition.y;
        z = mStartPosition.z;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    } else {
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        x5 = playerPosition->x;
        y = playerPosition->y;
        z = playerPosition->z;
        if (!sPlayerMgr2->isPlayerScaled()) {
            makeVector(&offset, *sPlayerMgr2->mPlayerAngle, -3.0f);
        } else {
            PlayerWallInfo* wallInfo = sPlayerMgr2->mWallInfo;
            f32 x10 = wallInfo->mNormal.x;
            f32 y2 = wallInfo->mNormal.y;
            offset.z = wallInfo->mNormal.z;
            offset.x = x10;
            offset.y = y2;
            offset.setMul(offset, 2.0f);
        }
    }
    mStateValue = mPosition.y;
    mAngle = (s32)(s32)0x80000000;
    mTargetAngle = (s32)(s32)0x80000000;
    mFollowPosition.x = x5;
    mFollowPosition.y = y;
    mFollowPosition.z = z;
    mFollowPosition.y += 14.0f;
    mFollowPosition.setAdd(mFollowPosition, offset);
    mPosition = mFollowPosition;
    center.setAdd(mStartPosition, sEnemyKnuckleMasterAreaOffset);
    fromCenter.setSub(mPosition, center);
    f32 z2 = fromCenter.z;
    if (!(z2 < 0.0f)) {
        if (fromCenter.x <= 8.65f) goto L8C;
        fromCenter.x = 8.65f;
    } else {
        f32 x26 = fromCenter.x;
        if (__builtin_sqrtf(x26 * x26 + z2 * z2) <= 8.65f) goto L8C;
        f32 y3 = fromCenter.y;
        f32 distance = __builtin_sqrtf(x26 * x26 + y3 * y3 + z2 * z2);
        if (distance > 0.0f) {
            f32 scale = 8.65f / distance;
            fromCenter.z = z2 * scale;
            fromCenter.x = x26 * scale;
            fromCenter.y = y3 * scale;
        }
    }
    mPosition.setAdd(fromCenter, center);
L8C:;
    if (0x40800000 < bits(fromCenter.z)) {
        fromCenter.z = 4.0f;
        mPosition.setAdd(fromCenter, center);
    }
    mFistShadow->setVisible(true);
    shadowPosition = mFollowPosition;
    mFistShadow->setPosition(&shadowPosition);
    sead::Matrix33f* shadowMatrix = mFistShadow->editRotation();
    sinCos((f32*)sine, &cosine, mAngle);
    f32 cosine2 = cosine;
    f32 x45 = field<f32>(sine, 0x0);
    shadowMatrix->m[1][1] = 1.0f;
    shadowMatrix->m[2][1] = 0.0f;
    shadowMatrix->m[1][0] = 0.0f;
    shadowMatrix->m[1][2] = 0.0f;
    shadowMatrix->m[0][1] = 0.0f;
    shadowMatrix->m[0][0] = cosine2;
    shadowMatrix->m[0][2] = x45;
    shadowMatrix->m[2][0] = -x45;
    shadowMatrix->m[2][2] = cosine2;
    mStateTimer.mDuration = 0x5A;
    mStateTimer.mRate = 0.011111111f;
    mStateTimer.mTime = 0;
    mAppearTimer.mDuration = 0x50;
    mAppearTimer.mRate = 0.0125f;
    mAppearTimer.mTime = 0;
    mStep = 0;
    mFadeTimer.mDuration = 0x14;
    mFadeTimer.mRate = 0.05f;
    mFadeTimer.mTime = 0;
    changeAnim(0, -1, 0);
}

void EnemyKnuckleMaster::executeSlapAttack()
{
    sead::Vector3f playerMove;
    sead::Vector3f areaCenter;
    s32 target[3];
    sead::Vector3f center;
    sead::Vector3f fromCenter;
    sead::Vector3f toTarget;
    s32 isPlayerInWall;
    u32 time4;
    s32 hasNextSlap;
    s32 v2;
    f32 lifeRate_;
    s32 waitFrames;
    s32 y;
    f32 z;
    s32 nextState;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) {
        isPlayerInWall = 0;
    } else {
        if (sPlayerMgr2->isPlayerScaled()) {
            isPlayerInWall = 1;
        } else {
            isPlayerInWall = 0;
        }
        if (sPlayerMgr2->isFallingIntoHole()) {
            v2 = 1;
            goto L14;
        }
    }
    v2 = 0;
L14:;
    s32 isPlayerFalling = v2;
    u32 time = mBlockedTimer.mTime;
    if (time < mBlockedTimer.mDuration) mBlockedTimer.mTime = (s32)time + 1;
    if (isAttackBlocked()) {
        mBlockedTimer.mDuration = 0x1E;
        mBlockedTimer.mRate = 0.033333335f;
        mBlockedTimer.mTime = 0;
    }
    if (!mWasPlayerInWall && isPlayerInWall != 0 && mSlapRepeats == 0) mWasPlayerInWall = true;
    u32 time2 = mStateTimer.mTime;
    if (time2 < mStateTimer.mDuration) mStateTimer.mTime = (s32)time2 + 1;
    u16 step = mStep;
    f32 height = mPosition.y - mStartPosition.y;
    if (height < 0.0f) height = 0.0f;
    f32 heightBits = height;
    if (step == 0) {
        keepInArea(&mPosition);
        updateShadow();
        bool isOnFloor = isOnGround();
        if (!isOnFloor || heightBits >= 1.0f) {
            s32 flags = mContactFlags.mFlags;
            if ((flags & 0x400) == 0 && (flags & 0x800) == 0 && heightBits >= 0.01f) {
                u32 time3 = mAttackTimer.mTime;
                if (time3 < mAttackTimer.mDuration) {
                    mAttackTimer.mTime = (s32)time3 + 1;
                    if (!isOnFloor) goto L75;
                    center.setAdd(mStartPosition, sEnemyKnuckleMasterAreaOffset);
                    ((sead::Vector3f*)((sead::SafeString*)target))->setSub(center, mPosition);
                    (f32&)((sead::SafeString*)target)->mStringTop = 0.0f;
                    ((sead::Vector3f*)((sead::SafeString*)target))->normalize();
                    mVelocity.setMulAdd(0.01f, *(sead::Vector3f*)((sead::SafeString*)target), mVelocity);
                    goto L75;
                }
            }
        }
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        new (((sead::SafeString*)target)) sead::SafeString("SE_KnuckleMaster_HIT_GROUND");
        playSE(sead::SafeString("SE_KnuckleMaster_HIT_GROUND"), NULL);
        mAttackTimer.mDuration = 0xF;
        mAttackTimer.mRate = 0.06666667f;
        mAttackTimer.mTime = 0;
        mStep = 1;
        goto L8C;
    }
L75:;
    if (mStep != 1) goto L103;
L8C:;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mGravity = 0.0f;
    time4 = mAttackTimer.mTime;
    hasNextSlap = 0;
    if (mAttackTimer.mDuration > time4) {
        mAttackTimer.mTime = (s32)time4 + 1;
    } else {
        s32 ptrNum = mSlapPoints.mPtrNum;
        if (ptrNum != 0) {
            if (isPlayerFalling == 0) {
                if (ptrNum >= 1) {
                    void* usedPoint = *mSlapPoints.mPtrs;
                    field<s32>(usedPoint, 0x0) = (s32)mFreeSlapPoint;
                    mFreeSlapPoint = usedPoint;
                }
                mSlapPoints.erase(0, 1);
                if (mSlapPoints.mPtrNum != 0) {
                    hasNextSlap = 1;
                    mWasPlayerInWall = false;
                    goto LC7;
                }
            } else {
                mHasPlayerFallen = true;
                s32 i = 0;
                if (ptrNum > 0) {
                    do {
                        void* droppedPoint = mSlapPoints.mPtrs[i];
                        i++;
                        field<s32>(droppedPoint, 0x0) = (s32)mFreeSlapPoint;
                        mFreeSlapPoint = droppedPoint;
                    } while (mSlapPoints.mPtrNum > i);
                }
                mSlapPoints.mPtrNum = 0;
            }
        }
        hasNextSlap = 0;
    }
    if (!isAnimEnd()) return;
LC7:;
    mGravity = 0.05f;
    if (mHasPlayerFallen) {
        mSlapRepeats = 0;
        mStateMachine.change(cState_Disappear);
        return;
    }
    if (hasNextSlap == 0) {
        if (isPlayerInWall == 0 && !mWasPlayerInWall) {
            nextState = 7;
            mSlapRepeats = 0;
        } else {
            mSlapRepeats++;
            nextState = 3;
        }
        mStateMachine.change(nextState);
        return;
    }
    mCodeMask = 0xD9F;
    mFollowRate = 0.05f;
    mMaxFollowSpeed = 0.0f;
    changeAnim(0, -1, 0);
    mStep = 2;
    lifeRate_ = getLifeRate();
    waitFrames = toInt(lifeRate_ * 45.0f + (1.0f - lifeRate_) * 45.0f);
    mAttackTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mAttackTimer.mRate = 0.0f;
    } else {
        mAttackTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mAttackTimer.mTime = 0;
    changeAnim(0, -1, 0);
L103:;
    if (mStep == 2) {
        areaCenter.setAdd(mStartPosition, sEnemyKnuckleMasterAreaOffset);
        fromCenter.setSub(mPosition, areaCenter);
        f32 x56 = fromCenter.x;
        z = fromCenter.z;
        getTargetPosition((sead::Vector3f*)((sead::SafeString*)target));
        y = bits(mStartPosition.y);
        s32 v24 = bits(__builtin_sqrtf(x56 * x56 + z * z));
        s32 v25 = 0x410A6666;
        if (v24 <= v25) {
            v24 = isPlayerInWall;
            v25 = 0;
        }
        ((sead::SafeString*)target)->mStringTop = (const char*)y;
        if (v24 != v25 || !sPlayerMgr2) {
            playerMove.x = 0.0f;
            playerMove.y = 0.0f;
            playerMove.z = 0.0f;
        } else {
            sead::Vector3f* playerVelocity = sPlayerMgr2->mPlayerVelocity;
            f32 x57 = playerVelocity->x;
            f32 y2 = playerVelocity->y;
            playerMove.z = playerVelocity->z;
            playerMove.x = x57;
            playerMove.y = y2;
        }
        follow((sead::Vector3f*)((sead::SafeString*)target), true, 6.0f);
        u32 time5 = mAttackTimer.mTime;
        if (time5 >= mAttackTimer.mDuration) {
            mStep = 0;
            mAttackTimer.mDuration = 0x3C;
            mAttackTimer.mRate = 0.016666668f;
            mAttackTimer.mTime = 0;
            mIsAttacking = true;
            mVelocity.y = 0.8f;
            ((sead::Vector3f*)((sead::SafeString*)target))->setMulAdd(28.0f, playerMove, *(sead::Vector3f*)((sead::SafeString*)target));
            keepInArea((sead::Vector3f*)((sead::SafeString*)target));
            toTarget.setSub(*(sead::Vector3f*)((sead::SafeString*)target), mPosition);
            mVelocity.x = toTarget.x * 0.035714287f;
            mVelocity.z = toTarget.z * 0.035714287f;
            playAnim(2, -1, 0);
            return;
        }
        mAttackTimer.mTime = (s32)time5 + 1;
    }
}

void EnemyKnuckleMaster::exitFAppear(s32 next)
{
    ActorModel* model = mModel;
    if (model) {
        model->mAlpha = 1.0f;
        mEnemyFlags |= 1;
    }
    mIsAttacking = false;
    mStateValue = 0.0f;
    mFollowRate = 0.05f;
    mMaxFollowSpeed = 0.0f;
    mGravity = 0.05f;
}

void EnemyKnuckleMaster::enableAttacks(s32 next)
{
    mEnemyFlags |= 4;
    mParts.enableAttacks(1);
}

void EnemyKnuckleMaster::enterFAppear()
{
    f32 sine;
    f32 cosine;
    sead::Vector3f offset;
    f32 x;
    f32 y;
    f32 z;
    mCodeMask = 0xD9F;
    mEnemyFlags |= 0xB5;
    mModel->mAlpha = 0.0f;
    changeAnim(0, -1, 0);
    mEnemyFlags |= 2;
    mFollowStartTimer.mDuration = 0x1E;
    mFollowStartTimer.mRate = 0.033333335f;
    mFollowStartTimer.mTime = 0;
    mFollowRate = 0.05f;
    mMaxFollowSpeed = 0.0f;
    mGravity = 0.05f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    f32 x5 = mStartPosition.x;
    y = mStartPosition.y;
    z = mStartPosition.z;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    mStateValue = mPosition.y;
    mFollowPosition.x = x5;
    mFollowPosition.y = y;
    mFollowPosition.z = z;
    mFollowPosition.y += 14.0f;
    mFollowPosition.setAdd(mFollowPosition, offset);
    mPosition = mFollowPosition;
    mFistShadow->setVisible(true);
    mFistShadow->setPosition(&mFollowPosition);
    sead::Matrix33f* shadowMatrix = mFistShadow->editRotation();
    sinCos(&sine, &cosine, mAngle);
    f32 sine2 = sine;
    f32 cosine2 = cosine;
    shadowMatrix->m[2][1] = 0.0f;
    shadowMatrix->m[1][0] = 0.0f;
    shadowMatrix->m[1][1] = 1.0f;
    shadowMatrix->m[1][2] = 0.0f;
    shadowMatrix->m[0][1] = 0.0f;
    shadowMatrix->m[0][0] = cosine2;
    shadowMatrix->m[0][2] = sine2;
    shadowMatrix->m[2][0] = -sine2;
    shadowMatrix->m[2][2] = cosine2;
    mStateTimer.mDuration = 0x5A;
    mStateTimer.mRate = 0.011111111f;
    mStateTimer.mTime = 0;
    mAppearTimer.mDuration = 0x1E;
    mAppearTimer.mRate = 0.033333335f;
    mAppearTimer.mTime = 0;
    mStep = 0;
    mFadeTimer.mDuration = 0x14;
    mFadeTimer.mRate = 0.05f;
    mFadeTimer.mTime = 0;
    changeAnim(0, -1, 0);
    mCameraTarget = mStartPosition;
    mCameraTarget.y += 2.5f;
    mCameraTarget.z += 1.0f;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mCameraTarget;
    mBossEvent.startEntry(-1, -1);
}

void EnemyKnuckleMaster::enterLevelUp()
{
    mEnemyFlags |= 0x200;
    mCameraTarget = mPosition;
    mCameraTarget.y += 2.5f;
    mCameraTarget.z += 1.0f;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mCameraTarget;
    mBossEvent.start(-1, -1, false);
    playAnim(0xD, -1, 0);
    playMaterialAnim(0, 0);
    ActorModel* actorModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    actorModel->mFlags |= 0x90000;
    mEnemyFlags = (mEnemyFlags | 0x200) & ~4;
    mParts.enableAttacks(0);
}

void EnemyKnuckleMaster::enterReaction()
{
    mEnemyFlags |= 0x30;
    mGravity = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyKnuckleMaster::enterDisappear()
{
    f32 x;
    mEnemyFlags = (mEnemyFlags & ~0x84 | 0x33) & ~4;
    mParts.enableAttacks(0);
    mFistShadow->setVisible(true);
    mModel->mAlpha = 1.0f;
    mFollowRate = 0.0f;
    mGravity = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStateValue = mPosition.y;
    changeAnim(0, -1, 0);
}

void EnemyKnuckleMaster::executeKnuckleAttack()
{
    sead::Vector3f direction;
    sead::Vector3f toTarget;
    sead::Vector3f attackDirection;
    sead::Vector3f target;
    f32 turnRate;
    f32 x;
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) mStateTimer.mTime = (s32)time + 1;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    getTargetPosition(&target);
    target.y = mStartPosition.y;
    s32 step = (s16)mStep;
    if (step == 0) {
        keepDistance(&target, 2.0f, 4.0f);
        u32 time2 = mAttackTimer.mTime;
        if (time2 >= mAttackTimer.mDuration) {
            playAnim(3, -1, 0);
            mStateValue = -0.35f;
            makeVector(&mVelocity, mAngle, -0.35f);
            mAttackTimer.mDuration = 0x78;
            mAttackTimer.mRate = 0.008333334f;
            mAttackTimer.mTime = 0;
            mStep++;
            return;
        }
        mAttackTimer.mTime = (s32)time2 + 1;
    } else if (step == 1) {
        toTarget.setSub(target, mPosition);
        f32 x17 = 0.75f;
        toTarget.y = 0.0f;
        s32 anim = getAnim();
        if (anim == 3 && isAnimEnd()) playAnim(5, -1, 0);
        s32 framesLeft = mAttackTimer.mDuration - mAttackTimer.mTime;
        if (toTarget.x == 0.0f) {
        }
        if (framesLeft <= 0x1E) {
            turnRate = mTurnRate * 0.85f;
        } else {
            f32 stateValue = mStateValue;
            if (stateValue <= -0.35f) {
                x17 = 1.0f;
            } else if (!(stateValue >= 0.3f)) {
                x17 = -0.25f * (stateValue - -0.35f) / 0.65f + 1.0f;
            }
            turnRate = x17 * 0.3f;
        }
        mTurnRate = turnRate;
        updateDirections();
        s32 angle = mAngle;
        makeVector(&attackDirection, mSide.x * toTarget.x + mSide.y * toTarget.y + mSide.z * toTarget.z > 0.0f ? angle + 0x20000000 : angle + (s32)(s32)0xE0000000, 1.0f);
        attackDirection.y = 0.0f;
        updateAttackDirection(&attackDirection);
        chaseRate(&mTargetAngle, angleOf(toTarget), 0xB60B60, 0x15555555, 0.5f);
        chaseRate(&mAngle, mTargetAngle, 0, 0x38E38E3, mTurnRate);
        follow(&target, false, 0.5f);
        f32 stateValue2 = mStateValue;
        if (stateValue2 >= 0.0f && mAttackTimer.mTime <= 0x2D) {
            mStateValue = 0.0f;
        } else {
            f32 acceleration = (0.3f - stateValue2) * 0.25f;
            if (!(acceleration > 0.0f)) acceleration = -acceleration;
            if (acceleration < 0.0f) {
                acceleration = 0.0f;
            } else if (acceleration > 0.02f) {
                acceleration = 0.02f;
            }
            chase(&mStateValue, 0.3f, acceleration);
        }
        makeVector(&mVelocity, mAngle, mStateValue);
        mContactNormal.normalize();
        makeVector(&direction, mAngle, 1.0f);
        direction.y = 0.0f;
        f32 wallFacing = direction.x * mContactNormal.x + 0.0f * mContactNormal.y + direction.z * mContactNormal.z;
        sPlayerMgr2->isPlayerScaled();
        bool isAgainstWall = isOnWall();
        if (!isAgainstWall || wallFacing >= -0.707f) {
            u32 time3 = mAttackTimer.mTime;
            if (time3 < mAttackTimer.mDuration) {
                mAttackTimer.mTime = (s32)time3 + 1;
                goto L120;
            }
        } else if (!mWasBlocked) {
            mStateMachine.change(cState_Down);
            return;
        }
        playAnim(6, -1, 0);
        mStep++;
    L120:;
        bool isBlocked = isAttackBlocked();
        if (isBlocked && (s32)(mAttackTimer.mDuration - mAttackTimer.mTime) > 1) {
            mWasBlocked = true;
            mAttackTimer.mDuration = 1;
            mAttackTimer.mRate = 1.0f;
            mAttackTimer.mTime = 0;
        }
    } else if (step == 2) {
        follow(&target, false, 0.5f);
        mVelocity.setMul(mVelocity, 0.8f);
        bool isDone = isAnimEnd();
        if (isDone) mStateMachine.change(cState_Wait);
    }
}

void EnemyKnuckleMaster::exitSlapAttack(s32 next)
{
    ActorModel* model = mModel;
    if (model) {
        model->mAlpha = 1.0f;
        mEnemyFlags |= 1;
    }
    if (next != 4) {
        mIsAttacking = false;
        s32 i = 0;
        if (mSlapPoints.mPtrNum > 0) {
            do {
                void* point = mSlapPoints.mPtrs[i];
                i++;
                field<s32>(point, 0x0) = (s32)mFreeSlapPoint;
                mFreeSlapPoint = point;
            } while (mSlapPoints.mPtrNum > i);
        }
        mSlapPoints.mPtrNum = 0;
        mStateValue = 0.0f;
    }
}

void EnemyKnuckleMaster::enterSlapAttack()
{
    sead::Vector3f slapPoint;
    sead::Vector3f fromCenter;
    sead::Vector3f step;
    sead::Vector3f center;
    s32 j;
    f32 x;
    f32 y;
    f32 z;
    mCodeMask = 0xD9F;
    mEnemyFlags |= 0xB7;
    if ((u8)mStateMachine.mPrevState == cState_Reaction) {
        if (mStep == 1) {
            mGravity = 0.0f;
        } else {
            mGravity = 0.05f;
        }
        return;
    }
    mFollowRate = 0.05f;
    mMaxFollowSpeed = 0.0f;
    mGravity = 0.05f;
    f32 lifeRate_ = getLifeRate();
    s32 waitFrames = toInt(lifeRate_ * 45.0f + (1.0f - lifeRate_) * 45.0f);
    mAttackTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mAttackTimer.mRate = 0.0f;
    } else {
        mAttackTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mAttackTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 i = 0;
    if (mSlapPoints.mPtrNum > 0) {
        do {
            void* point = mSlapPoints.mPtrs[i];
            i++;
            field<s32>(point, 0x0) = (s32)mFreeSlapPoint;
            mFreeSlapPoint = point;
        } while (mSlapPoints.mPtrNum > i);
    }
    mSlapPoints.mPtrNum = 0;
    s32 slapNum = 3;
    slapPoint = mPosition;
    slapPoint.y = mStartPosition.y;
    if (mIsLeveledUp != 1) {
        j = 0;
    } else {
        j = 0;
        slapNum = (s32)getRandom()->getU32(2) + 3;
        if (slapNum <= 0) goto L96;
    }
    do {
        x = slapPoint.x;
        y = slapPoint.y;
        z = slapPoint.z;
        if (mSlapPoints.mPtrNum < mSlapPoints.mPtrNumMax) {
            void* freeSlapPoint = mFreeSlapPoint;
            if (freeSlapPoint) {
                mFreeSlapPoint = (void*)field<s32>(freeSlapPoint, 0x0);
                field<f32>(freeSlapPoint, 0x0) = x;
                field<f32>(freeSlapPoint, 0x4) = y;
                field<f32>(freeSlapPoint, 0x8) = z;
            }
            s32 ptrNum = mSlapPoints.mPtrNum;
            if (ptrNum < mSlapPoints.mPtrNumMax) {
                mSlapPoints.mPtrs[ptrNum] = freeSlapPoint;
                mSlapPoints.mPtrNum++;
            }
        }
        center.setAdd(mStartPosition, sEnemyKnuckleMasterAreaOffset);
        sead::Random* random = getRandom();
        f32 stepLength = random->getF32() * 2.0f + 2.5f;
        makeVector(&step, random->getU32(), stepLength);
        step.y = 0.0f;
        slapPoint.setAdd(slapPoint, step);
        fromCenter.setSub(slapPoint, center);
        f32 z2 = fromCenter.z;
        if (z2 > 0.0f) z2 = 0.0f;
        fromCenter.z = z2;
        f32 x19 = fromCenter.x;
        f32 x20 = __builtin_sqrtf(x19 * x19 + z2 * z2);
        if (x20 > 8.65f) slapPoint.setMulAdd(8.65f / x20, fromCenter, center);
        j++;
    } while (j < slapNum);
L96:;
    mCodeMask = 0xD9F;
    mFollowRate = 0.05f;
    mMaxFollowSpeed = 0.0f;
    mGravity = 0.05f;
    changeAnim(0, -1, 0);
    mStep = 2;
    mWasPlayerInWall = false;
    mHasPlayerFallen = false;
    mBlockedTimer.mDuration = 0;
    mBlockedTimer.mRate = 0.0f;
    mBlockedTimer.mTime = 0;
    changeAnim(0, -1, 0);
}
