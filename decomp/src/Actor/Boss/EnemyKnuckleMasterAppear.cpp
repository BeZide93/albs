#include "Actor/Boss/EnemyKnuckleMasterAppear.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyKnuckleMaster.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EnemyKnuckleMaster::executeAppear()
{
    f32 sine;
    sead::Vector3f toTarget;
    sead::Vector3f targetPosition;
    s32 cosine[2];
    sead::Vector3f shadowPosition;
    f32 y;
    f32 progress;
    f32 z;
    u32 duration = mStateTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mStateTimer.mTime;
        if ((s32)time != 0) {
            progress = duration <= time ? 1.0f : (f32)(u32)time * mStateTimer.mRate;
            goto L15;
        }
    }
    progress = 0.0f;
L15:;
    u32 time2 = mStateTimer.mTime;
    if (time2 < duration) mStateTimer.mTime = (s32)time2 + 1;
    ActorModel* model = mModel;
    s32 isStateDone = time2 < duration ? 0 : 1;
    if (model) {
        if (isStateDone == 0) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mPosition.y = mStateValue + 14.0f;
        } else {
            mEnemyFlags |= 0x81;
            u32 time3 = mFadeTimer.mTime;
            u32 duration2 = mFadeTimer.mDuration;
            if (time3 >= duration2) {
                model->mAlpha = 1.0f;
            } else {
                u32 v2 = duration2;
                s32 v3 = 0;
                if ((s32)v2 != v3) {
                    v2 = (s32)time3 + 1;
                    v3 = 0;
                }
                mFadeTimer.mTime = (s32)time3 + 1;
                model->mAlpha = (s32)v2 == v3 ? 0.0f : (duration2 <= (s32)time3 + 1 ? 1.0f : (f32)(u32)((s32)time3 + 1) * mFadeTimer.mRate);
            }
        }
    }
    f32 height = mPosition.y - mStartPosition.y;
    if (height < 0.0f) height = 0.0f;
    f32 heightRate = height * 0.071428575f;
    getTargetPosition(&targetPosition);
    targetPosition.y = mPosition.y;
    toTarget.setSub(targetPosition, mFollowPosition);
    f32 x8 = toTarget.x;
    z = toTarget.z;
    s32 isDone = 0;
    f32 heightDistance = mStateValue + 6.0f - mPosition.y;
    if (isStateDone != 0) {
        u32 time4 = mAppearTimer.mTime;
        if (time4 < mAppearTimer.mDuration) {
            mAppearTimer.mTime = (s32)time4 + 1;
        } else {
            isDone = 1;
        }
    }
    if (mStep == 0) {
        s32 targetAngle = angleOf(toTarget);
        y = mVelocity.y;
        mTargetAngle = targetAngle;
        mVelocity.y = (y + heightDistance * 0.1f) * 0.9f;
        if (isDone != 0) {
            mStateMachine.change(!mIsLeveledUp ? 7 : 6);
            return;
        }
    }
    if (progress < 1.0f) {
        mAngle = mTargetAngle;
    } else {
        f32 distanceRate = (x8 * x8 + z * z) * 0.25f;
        if (distanceRate < 0.0f) {
            distanceRate = 0.0f;
        } else if (distanceRate > 1.0f) {
            distanceRate = 1.0f;
        }
        chaseRate(&mAngle, mTargetAngle, 0xB60B60, 0x15555555, distanceRate * 0.4f);
    }
    if (mStep != 0) {
        mFollowRate = 0.05f;
    } else {
        mFollowRate = 0.05f + (1.0f - heightRate) * 0.06999999f;
    }
    f32 minSpeed = 0.0f;
    if (isStateDone == 0) {
        chase(&mMaxFollowSpeed, 0.06f, 0.0008f);
    } else {
        chase(&mMaxFollowSpeed, 0.2f, 0.0016f);
        f32 maxFollowSpeed = mMaxFollowSpeed;
        minSpeed = maxFollowSpeed < 0.06f ? maxFollowSpeed : 0.06f;
    }
    chaseRate(&mFollowPosition, targetPosition, mFollowRate, minSpeed, mMaxFollowSpeed);
    mFollowPosition.y = mPosition.y;
    mPosition.x = mFollowPosition.x;
    mPosition.z = mFollowPosition.z;
    if (mFistShadow) {
        shadowPosition = mFollowPosition;
        f32 maxShadowY = mStateValue + (1.0f - progress * 0.75f) * 14.0f;
        if (mPosition.y > maxShadowY) shadowPosition.y = maxShadowY;
        mFistShadow->setPosition(&shadowPosition);
        sead::Matrix33f* shadowMatrix = mFistShadow->editRotation();
        sinCos(&sine, (f32*)cosine, mAngle);
        f32 sine2 = sine;
        f32 x34 = field<f32>(cosine, 0x0);
        shadowMatrix->m[2][1] = 0.0f;
        shadowMatrix->m[1][0] = 0.0f;
        shadowMatrix->m[1][1] = 1.0f;
        shadowMatrix->m[1][2] = 0.0f;
        shadowMatrix->m[0][1] = 0.0f;
        shadowMatrix->m[0][0] = x34;
        shadowMatrix->m[0][2] = sine2;
        shadowMatrix->m[2][0] = -sine2;
        shadowMatrix->m[2][2] = x34;
    }
}
