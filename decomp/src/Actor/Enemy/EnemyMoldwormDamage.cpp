#include "Actor/Enemy/EnemyMoldwormDamage.hpp"

#include "Actor/Enemy/EnemyMoldworm.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

EnemyMoldwormTrailPoint::EnemyMoldwormTrailPoint()
{
    mAngle = 0;
    mRoll = 0;
}

void EnemyMoldworm::executeDamage()
{
    sead::Vector3f toTail;
    mSegmentInterval = 5.0f;
    mRoll = 0;
    mWavePhase = 0;
    f32 y = mVelocity.y;
    f32 speed = mSpeed;
    f32 newSpeed = speed + -speed * 0.25f;
    mSpeed = newSpeed;
    setVelocity(mAngle + (s32)(s32)0x80000000, newSpeed);
    mVelocity.y = y;
    if (mSpeed < 0.1f) {
        f32 speedY = y - 0.005f;
        if (speedY < -0.5f) speedY = -0.5f;
        mVelocity.y = speedY;
    }
    mPosition.setAdd(mPosition, mVelocity);
    if (isAnimEnd()) {
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
        mSpeed = 0.0f;
        f32 animFrameMax3 = getAnimFrameMax();
        if (animFrameMax3 == mTailAnimFrame && isOnGround()) {
            u32 time = mTimer.mTime;
            if (mTimer.mDuration > time) {
                mTimer.mTime = (s32)time + 1;
            } else {
                if (mDamagePhase == 1) mDamagePhase = 2;
                toTail.setSub(mTailPosition, mPosition);
                f32 toTailX = toTail.x;
                f32 toTailZ = toTail.z;
                if (toTailX * toTailX + toTailZ * toTailZ <= 0.25f) {
                    s32 i = 0;
                    do {
                        f32 y2 = mPosition.y;
                        f32 z2 = mPosition.z;
                        EnemyMoldwormTrailPoint* point = &mTrail[i];
                        i++;
                        point->mPosition.x = mPosition.x;
                        point->mPosition.y = y2;
                        point->mPosition.z = z2;
                        s32 angle = mAngle;
                        point->mRoll = 0;
                        point->mAngle = angle;
                        point->mAnimFrame = 0.0f;
                    } while (i != 0x64);
                    if (mLife > 0) {
                        mVelocity.x = 0.0f;
                        mVelocity.z = 0.0f;
                        mSpeed = 0.0f;
                        mSegmentInterval = 11.0f;
                        mDamagePhase = 0;
                        mStateMachine.change(cState_AttackMove);
                        mMovePhase = 2;
                        return;
                    }
                    mStateMachine.change(cState_Die);
                }
            }
        }
    }
}

void EnemyMoldworm::playAppear()
{
    s32 effect[2];
    if (!mHasPlayedAppear) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Appear");
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyFireMoldworm) {
            playSE(sead::SafeString("SE_Moldworm_APPEAR"), NULL);
        } else {
            playSE(sead::SafeString("SE_FireMoldworm_APPEAR"), NULL);
        }
        mHasPlayedAppear = true;
    }
}
