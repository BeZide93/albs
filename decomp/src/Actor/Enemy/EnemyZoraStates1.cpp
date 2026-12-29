#include "Actor/Enemy/EnemyZoraStates1.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyKuChaseStates.hpp"
#include "Actor/Enemy/EnemyZoraBase.hpp"
#include "Actor/Enemy/EnemyZoraStates2.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/ObjZoraFire.hpp"
#include "Actor/TagRupeeAppear.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyZoraBase::executeAppear()
{
    f32 x;
    EaseOutAngle* ease = mEase;
    ease->mValue = stepEaseOut(&ease->mProgress, ease->mFrom, ease->mTo, ease->mStep);
    mShadowSize = mEase->mValue;
    s32 pointIndex = mPointIndex;
    sead::Vector3f* point = &mPoints[safeIndex(pointIndex, 32)];
    mPosition.x = point->x;
    mPosition.y = point->y;
    mPosition.z = point->z;
    mPosition.y += 0.0f;
    if ((s32)mStateMachine.mTimer == 0x14) mEnemyFlags |= 0x84;
    bool v3 = isAnimEnd();
    if (v3) {
        mEnemyFlags |= 0x84;
        mStateMachine.change(cState_Rotate);
    }
}

void EnemyZoraBase::executeAttack()
{
    sead::Vector3f firePosition;
    sead::Matrix34f mouthMatrix;
    sead::Vector3f* target;
    f32 x;
    if ((s32)mStateMachine.mTimer == 9) {
        s32 mouthJoint = mMouthJoint;
        nn::math::MTX34Copy(&mouthMatrix, &mModel->mSkeletonState->mMatrices[mouthJoint]);
        if (!mTargetsPlayer) {
            target = &mTargetPoint;
        } else {
            target = Actor::getPlayerPosition();
        }
        f32 targetY = target->y;
        firePosition.x = mouthMatrix.m[0][3];
        firePosition.y = mouthMatrix.m[1][3];
        firePosition.z = mouthMatrix.m[2][3];
        moveByAngle(&firePosition, mAngle, 0.25f);
        if (!mTargetsPlayer) {
            u32 randomAngle = getRandom()->getU32(0x15555555);
            mAngle = randomAngle - (0x15555555 >> 1) + mAngle;
        }
        s32 actorId = getActorId();
        ObjZoraFire::spawn(&firePosition, mAngle, actorId, targetY);
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyKu) {
            playSE(sead::SafeString("SE_Zora_V_SHOT"), NULL);
        } else {
            playSE(sead::SafeString("SE_Ku_V_SHOT"), NULL);
        }
    }
    if (isAnimEnd()) mStateMachine.change(cState_AttackWait);
}

void EnemyZoraBase::executeRotate()
{
    sead::Vector3f toTarget;
    sead::Vector3f delta;
    sead::Vector3f* target;
    EaseOutAngle* ease = mEase;
    ease->mValue = stepEaseOut(&ease->mProgress, ease->mFrom, ease->mTo, ease->mStep);
    mAngle = mEase->getAngle();
    if (bits(mEase->mProgress) == 0x3F800000 && isAnimEnd()) {
        if (!mTargetsPlayer) {
            target = &mTargetPoint;
        } else {
            target = Actor::getPlayerPosition();
        }
        delta.setSub(*target, mPosition);
        toTarget = delta;
        angleOf(toTarget);
        mStateMachine.change(cState_ReRotate);
    }
}

void EnemyZoraBase::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    ActorBase*** args = (ActorBase***)(u16)mArgs[1];
    if ((u32)(s32)args == (u32)1) {
        ActorMgr* sActorMgr2 = sActorMgr;
        args = &sActorMgr2->mTable.mEnd;
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** actorsEnd = *args;
        while (actors != actorsEnd) {
            ActorBase* rupeeTag = *actors;
            args = (ActorBase***)data_00726620;
            rupeeTag = sead::DynamicCast<TagRupeeAppear>(rupeeTag);
            if (rupeeTag) {
                field<s32>(rupeeTag, 0x320) = bits(mPosition.x);
                field<s32>(rupeeTag, 0x324) = bits(mPosition.y);
                args = (ActorBase***)bits(mPosition.z);
                field<s32>(rupeeTag, 0x328) = (s32)args;
            }
            actors = &actors[1];
        }
    }
}

void EnemyZoraBase::executePreWait()
{
    f32 z;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 minTargetDistanceSq = 1000000.0f;
    s32 pointNum = mPointNum;
    sead::Vector3f* vector3f = playerPosition;
    f32 playerDistanceSqMin = minTargetDistanceSq;
    s32 nearest = -1;
    s32 i = 0;
    if (pointNum > 0) {
        f32 x3 = vector3f->x;
        z = vector3f->z;
        do {
            sead::Vector3f* point = &mPoints[safeIndex(i, 32)];
            f32 x4 = x3 - point->x;
            f32 x5 = z - point->z;
            f32 distanceSq = x4 * x4 + x5 * x5;
            if (5.5f * 5.5f > distanceSq && (nearest == -1 || playerDistanceSqMin > distanceSq)) {
                playerDistanceSqMin = distanceSq;
                nearest = i;
            }
            i++;
        } while (pointNum > i);
    }
    mTargetsPlayer = true;
    if (!mHasTargetPoint) {
        if (nearest == -1) return;
    } else if (nearest == -1) {
        nearest = -1;
        s32 j = 0;
        if (pointNum <= 0) return;
        f32 x7 = mTargetPoint.x;
        f32 z2 = mTargetPoint.z;
        do {
            sead::Vector3f* point2 = &mPoints[safeIndex(j, 32)];
            f32 x8 = x7 - point2->x;
            f32 x9 = z2 - point2->z;
            f32 distanceSq2 = x8 * x8 + x9 * x9;
            if (10.0f * 10.0f > distanceSq2 && (nearest == -1 || minTargetDistanceSq > distanceSq2)) {
                minTargetDistanceSq = distanceSq2;
                nearest = j;
            }
            j++;
        } while (pointNum > j);
        if (nearest == -1) return;
        mTargetsPlayer = false;
    }
    if ((s32)mStateMachine.mTimer > 2) {
        sead::Vector3f* vector3f4 = &mPoints[safeIndex(nearest, 32)];
        mPointIndex = nearest;
        mPosition.x = vector3f4->x;
        mPosition.y = vector3f4->y;
        mPosition.z = vector3f4->z;
        mPosition.y += 0.0f;
        mStateMachine.change(cState_Wait);
    }
}

void EnemyZoraBase::enterWait()
{
    playAnim(1, -1, 0);
    setAnimFrame(0.0f);
    setAnimSpeed(0.0f);
    mAngle = 0;
    if (!mIsFirstWait) {
        mWaitTimer.mDuration = 0x32;
        mWaitTimer.mRate = 0.02f;
        mWaitTimer.mTime = 0;
        return;
    }
    s32 firstWaitFrames = mFirstWaitFrames;
    mWaitTimer.mDuration = firstWaitFrames;
    if (firstWaitFrames == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)firstWaitFrames;
    }
    mWaitTimer.mTime = 0;
}

void EnemyZoraBase::executeReRotate()
{
    EaseOutAngle* ease = mEase;
    ease->mValue = stepEaseOut(&ease->mProgress, ease->mFrom, ease->mTo, ease->mStep);
    mAngle = mEase->getAngle();
    if (bits(mEase->mProgress) == 0x3F800000 && isAnimEnd()) mStateMachine.change(cState_Attack);
}

void EnemyZoraBase::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_PreWait) return;
    mStateMachine.change(mLife <= 0 ? 9 : 7);
}

void EnemyZoraBase::executeDisappear()
{
    if ((s32)mStateMachine.mTimer == 0x1E) mEnemyFlags &= ~128;
    EaseOutAngle* ease = mEase;
    ease->mValue = stepEaseOut(&ease->mProgress, ease->mTo, ease->mFrom, ease->mStep);
    if ((s32)mStateMachine.mTimer > 0x1E) mShadowSize = mEase->mValue;
    s32 pointIndex = mPointIndex;
    mPosition.y = mPoints[safeIndex(pointIndex, 32)].y;
    bool v3 = isAnimEnd();
    if (v3) mStateMachine.change(cState_PreWait);
}
