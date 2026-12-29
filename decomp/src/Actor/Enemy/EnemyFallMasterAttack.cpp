#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/CastLine.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyFallMaster.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/FloorKind.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern sead::Vector2f sEnemyFallMasterGroundCheckOffsets[4];

void EnemyFallMaster::executeAppear()
{
    f32 f0;                                                 // the declaration lacks this one
    s32 bd0[33];
    f32 appearRate;
    f32 z;
    s32 newTargetAngle;
    f32 followMaxStep3;
    f32 newChaseMaxStep;
    f32 newMaxStep;
    s32 followMaxStep4;
    f32 y;
    u32 duration = mStateTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mStateTimer.mTime;
        if ((s32)time != 0) {
            if (duration <= time) {
                appearRate = 1.0f;
                goto L14;
            }
            f0 = (f32)(u32)time;
            appearRate = f0 * mStateTimer.mRate;
            goto L14;
        }
    }
    appearRate = 0.0f;
L14:;
    u32 time2 = mStateTimer.mTime;
    if (time2 < duration) mStateTimer.mTime = (s32)time2 + 1;
    ActorModel* model = mModel;
    s32 isTimeUp = time2 < duration ? 0 : 1;
    if (model) {
        if (isTimeUp == 0) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mPosition.y = mBaseHeight + 16.0f;
        } else {
            mEnemyFlags |= 1;
            u32 duration2 = mFadeInTimer.mDuration;
            u32 time3 = mFadeInTimer.mTime;
            if (time3 >= duration2) {
                model->mAlpha = 1.0f;
                mEnemyFlags |= 0x30;
            } else {
                u32 v2 = duration2;
                s32 v3 = 0;
                if ((s32)v2 != v3) {
                    f0 = flt((s32)time3 + 1);
                    v2 = (s32)time3 + 1;
                    v3 = 0;
                }
                mFadeInTimer.mTime = (s32)time3 + 1;
                model->mAlpha = (s32)v2 == v3 ? 0.0f : (duration2 > (u32)bits(f0) ? (f32)(u32)bits(f0) * mFadeInTimer.mRate : 1.0f);
            }
        }
    }
    y = mPosition.y;
    bool hasGroundHeight = mHasGroundHeight;
    f32 fallHeight = y - (mStartPosition.y - 0.05f);
    if (fallHeight < 0.0f) fallHeight = 0.0f;
    u16 step = mStep;
    s32 isBelowGround = !hasGroundHeight || !(mGroundHeight > y) ? 0 : 1;
    if (step == 1) {
        bool isGrounded = isOnGround();
        if (!isGrounded) {
            s32 flags = mContactFlags.mFlags;
            if ((flags & 0x400) == 0 && (flags & 0x800) == 0 && fallHeight >= 0.01f && isBelowGround == 0) goto L59;
        }
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        bool isInLava = touchesLava();
        if (!isInLava) {
            bool isGrounded2 = isOnGround();
            if ((isGrounded2 | isBelowGround) != 0) {
                if (isBelowGround == 0) goto LA7;
                mPosition.y = mGroundHeight;
                goto LA7;
            }
        } else {
            FloorKind floorKind = getFloorKind(&mPosition, true, NULL, false);
            if (floorKind != cFloorKind_Lava) goto LA7;
        }
        mStateMachine.change(cState_AirWait);
        return;
    LA7:;
        startLandAttack();
        mStateMachine.change(cState_Wait);
        return;
    }
L59:;
    s32 isPlayerSafe = 0;
    f32 heightRate = fallHeight * 0.0625f;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled()) {
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        ((sead::Vector3f*)((s32)bd0 + 0x1C))->setSub(*playerPosition, mPosition);
        f32 x20 = field<f32>(bd0, 0x1C);
        f32 x21 = field<f32>(bd0, 0x20);
        f32 x22 = field<f32>(bd0, 0x24);
        if (x20 * x20 + x21 * x21 + x22 * x22 < 1.0f && !sPlayerMgr2->isInvincible() && sPlayerMgr2->startDamageGrab()) {
            mStateMachine.change(cState_Attack);
            return;
        }
        field<s32>(bd0, 0xC) = bits(playerPosition->x);
        field<s32>(bd0, 0x14) = bits(playerPosition->z);
        field<s32>(bd0, 0x10) = bits(mPosition.y);
    } else {
        isPlayerSafe = 1;
        field<s32>(bd0, 0xC) = bits(mFollowPosition.x);
        field<s32>(bd0, 0x14) = bits(mFollowPosition.z);
        field<s32>(bd0, 0x10) = bits(mPosition.y);
    }
    ((sead::Vector3f*)((s32)bd0 + 0x30))->setSub(*(sead::Vector3f*)((s32)bd0 + 0xC), mFollowPosition);
    f32 toTargetX = field<f32>(bd0, 0x30);
    f32 toTargetZ = field<f32>(bd0, 0x38);
    s32 isChaseOver = 0;
    f32 riseLeft = mBaseHeight + 8.0f - mPosition.y;
    if (isTimeUp != 0) {
        if (isPlayerSafe == 0) {
            u32 time4 = mChaseTimer.mTime;
            if (time4 < mChaseTimer.mDuration) {
                mChaseTimer.mTime = (s32)time4 + 1;
                isChaseOver = 0;
                goto LEC;
            }
        }
        isChaseOver = 1;
    }
LEC:;
    if (riseLeft <= 0.1f || isChaseOver == 0) {
        if (mStep == 0) {
            f32 x34 = field<f32>(bd0, 0x38);
            if (x34 == 0.0f && toTargetX == 0.0f) {
                newTargetAngle = 0;
            } else if (!(x34 >= 0.0f)) {
                if (!(toTargetX >= 0.0f)) {
                    if (!(x34 <= toTargetX)) {
                        newTargetAngle = (s32)(s32)0xC0000000 - atanTable(x34 / toTargetX);
                    } else {
                        newTargetAngle = atanTable(toTargetX / x34) + (s32)(s32)0x80000000;
                    }
                } else if (!(-x34 >= toTargetX)) {
                    newTargetAngle = atanTable(-x34 / toTargetX) + 0x40000000;
                } else {
                    newTargetAngle = (s32)(s32)0x80000000 - atanTable(toTargetX / -x34);
                }
            } else if (!(toTargetX >= 0.0f)) {
                if (!(x34 >= -toTargetX)) {
                    newTargetAngle = atanTable(x34 / -toTargetX) + (s32)(s32)0xC0000000;
                } else {
                    newTargetAngle = -atanTable(-toTargetX / x34);
                }
            } else if (!(x34 >= toTargetX)) {
                newTargetAngle = 0x40000000 - atanTable(x34 / toTargetX);
            } else {
                newTargetAngle = atanTable(toTargetX / x34);
            }
            f32 y2 = mVelocity.y;
            mTargetAngle = newTargetAngle;
            mVelocity.y = (y2 + riseLeft * 0.1f) * 0.9f;
        }
    } else if (mStep == 0) {
        mStep = 1;
        mVelocity.y = 0.8f;
        playAnim(1, -1, 0);
        mGroundHeight = mStartPosition.y;
        mHasGroundHeight = false;
        for (s32 corner = 0; corner < 4; corner++) {
            f32 y3 = mPosition.y;
            z = mPosition.z;
            field<f32>(bd0, 0x24) = mPosition.x;
            field<f32>(bd0, 0x28) = y3;
            field<f32>(bd0, 0x2C) = z;
            f32 y4 = mPosition.y;
            f32 z2 = mPosition.z;
            field<f32>(bd0, 0x18) = mPosition.x;
            field<f32>(bd0, 0x1C) = y4;
            field<f32>(bd0, 0x20) = z2;
            new ((void*)((s32)bd0 + 0x48)) LineHit();
            sead::Vector2f* vector2f = &sEnemyFallMasterGroundCheckOffsets[corner];
            f32 x63 = vector2f->x;
            f32 y5 = vector2f->y;
            field<f32>(bd0, 0x24) += x63;
            field<f32>(bd0, 0x2C) += y5;
            field<f32>(bd0, 0x18) += x63;
            field<f32>(bd0, 0x20) += y5;
            field<f32>(bd0, 0x1C) = mGroundHeight;
            field<s32>(bd0, 0x0) = 0;
            field<s32>(bd0, 0x4) = 0;
            field<s32>(bd0, 0x8) = 0xF;
            bool hasHit = castLine(this, (sead::Vector3f*)((s32)bd0 + 0x24), (sead::Vector3f*)((s32)bd0 + 0x18), (LineHit*)((s32)bd0 + 0x48), field<s32>(bd0, 0x0), field<s32>(bd0, 0x4), field<s32>(bd0, 0x8));
            if (hasHit && field<s32>(bd0, 0x58) > 0x3F666666) {
                mGroundHeight = field<f32>(bd0, 0x4C);
                mHasGroundHeight = true;
            }
        }
    }
    if (appearRate < 1.0f) {
        mAngle = mTargetAngle;
    } else {
        f32 distanceRate = (toTargetX * toTargetX + toTargetZ * toTargetZ) * 0.25f;
        if (distanceRate < 0.0f) {
            distanceRate = 0.0f;
        } else if (distanceRate > 1.0f) {
            distanceRate = 1.0f;
        }
        chaseRate(&mAngle, mTargetAngle, 0xB60B60, 0x15555555, distanceRate * 0.4f);
    }
    s32 step2 = (s16)mStep;
    if (step2 != 0) {
        mFollowRate = 0.03f;
    } else {
        mFollowRate = 0.05f + (1.0f - heightRate) * 0.06999999f;
    }
    f32 minStep = 0.0f;
    if (isTimeUp == 0) {
        f32 followMaxStep = mFollowMaxStep;
        if (!(followMaxStep < 0.06f)) {
            if (!(followMaxStep > 0.06f)) goto L210;
            newMaxStep = followMaxStep - 0.0008f;
            if (!(newMaxStep <= 0.06f) && !(newMaxStep > followMaxStep)) goto L1D9;
        } else {
            newMaxStep = followMaxStep + 0.0008f;
            if (!(0.06f <= newMaxStep) && !(followMaxStep > newMaxStep)) goto L1D9;
        }
        mFollowMaxStep = 0.06f;
        goto L210;
    }
    if (step2 == 1) {
        minStep = 0.03f;
        f32 followMaxStep2 = mFollowMaxStep;
        f32 x73 = minStep;
        if (!(followMaxStep2 < x73)) {
            if (!(followMaxStep2 > x73)) goto L210;
            newMaxStep = followMaxStep2 - 0.2f;
            if (!(newMaxStep <= minStep) && !(newMaxStep > followMaxStep2)) goto L1D9;
        } else {
            newMaxStep = followMaxStep2 + 0.2f;
            if (!(minStep <= newMaxStep) && !(followMaxStep2 > newMaxStep)) goto L1D9;
        }
        mFollowMaxStep = minStep;
        goto L210;
    }
    followMaxStep3 = mFollowMaxStep;
    if (!(followMaxStep3 < 0.2f)) {
        if (!(followMaxStep3 > 0.2f)) goto L1F2;
        newChaseMaxStep = followMaxStep3 - 0.0016f;
        if (!(newChaseMaxStep <= 0.2f) && !(newChaseMaxStep > followMaxStep3)) goto L1F1;
    } else {
        newChaseMaxStep = followMaxStep3 + 0.0016f;
        if (!(0.2f <= newChaseMaxStep) && !(followMaxStep3 > newChaseMaxStep)) goto L1F1;
    }
    mFollowMaxStep = 0.2f;
    goto L1F2;
L1F1:;
    mFollowMaxStep = newChaseMaxStep;
L1F2:;
    followMaxStep4 = bits(mFollowMaxStep);
    minStep = 0x3D75C28F > followMaxStep4 ? flt(followMaxStep4) : 0.06f;
    goto L210;
L1D9:;
    mFollowMaxStep = newMaxStep;
L210:;
    chaseRate(&mFollowPosition, *(sead::Vector3f*)((s32)bd0 + 0xC), mFollowRate, minStep, mFollowMaxStep);
    mFollowPosition.y = mPosition.y;
    mPosition.x = mFollowPosition.x + 0.0f;
    mPosition.z = mFollowPosition.z + 0.0f;
    if (mFallShadow) {
        copy<3>(bd0, &mFollowPosition);
        f32 shadowHeight = mBaseHeight + (1.0f - appearRate * 0.75f) * 16.0f;
        if (mPosition.y > shadowHeight) field<f32>(bd0, 0x4) = shadowHeight;
        mFallShadow->setPosition((sead::Vector3f*)bd0);
    }
}

void EnemyFallMaster::executeAttack()
{
    sead::Vector3f shadowPosition;
    if (getAnim() == 2) {
        f32 heightLeft = mPosition.y - mStartPosition.y;
        u16 step = mStep;
        if (heightLeft < 0.0f) heightLeft = 0.0f;
        f32 x2 = heightLeft;
        if (step == 0 && (isOnGround() || touchesValley() || x2 < 0.01f)) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mStep = 1;
            if (isOnGround()) startLandAttack();
        }
        if (isAnimEnd()) {
            u32 time = mStateTimer.mTime;
            if (mStateTimer.mDuration <= time) {
                mStep = 2;
                playAnim(3, -1, 0);
                mStateTimer.mDuration = 0x3C;
                mStateTimer.mRate = 0.016666668f;
                mStateTimer.mTime = 0;
                return;
            }
            mStateTimer.mTime = (s32)time + 1;
        }
    } else if (isAnimEnd()) {
        mEnemyFlags &= ~0x30;
        f32 newVelocityY = mVelocity.y + 0.04f;
        if (newVelocityY > 0.7f) newVelocityY = 0.7f;
        mVelocity.y = newVelocityY;
        f32 startY = mStartPosition.y;
        f32 y2 = mPosition.y;
        mFollowPosition.y = y2;
        f32 raisedHeight = y2 - startY;
        mPosition.x = mFollowPosition.x;
        mPosition.z = mFollowPosition.z;
        Shadow* fallShadow = mFallShadow;
        if (raisedHeight > 16.0f) raisedHeight = 16.0f;
        f32 raisedRate = raisedHeight * 0.0625f;
        if (fallShadow) {
            shadowPosition = mFollowPosition;
            mFallShadow->setPosition(&shadowPosition);
        }
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && raisedRate >= 0.75f) {
            sPlayerMgr2->requestStageChange();
            mStateMachine.change(cState_AttackEnd);
        }
    }
}
