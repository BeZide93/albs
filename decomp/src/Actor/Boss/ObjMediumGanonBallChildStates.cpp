#include "Actor/Boss/ObjMediumGanonBallChildStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

void ObjMediumGanonBallChild::executeAttack()
{
    sead::Vector3f toPlayer;
    u32 time2;
    f32 x;
    u32 time = mSlowdownTimer.mTime;
    u32 duration = mSlowdownTimer.mDuration;
    if (time < duration) {
        time2 = (s32)time + 1;
        mSlowdownTimer.mTime = time2;
    } else {
        time2 = mSlowdownTimer.mTime;
    }
    s32 framesLeft = duration - time2;
    if (framesLeft <= 1) framesLeft = 1;
    f32 speed = mSpeed;
    mSpeed = speed + (0.15f - speed) * (1.0f / (f32)framesLeft);
    if (mIsTimeUp == 0) {
        u32 time3 = mLifeTimer.mTime;
        if (time3 >= mLifeTimer.mDuration) {
            mIsDead = true;
            mIsTimeUp = 1;
        } else {
            mLifeTimer.mTime = (s32)time3 + 1;
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            toPlayer.y = 0.0f;
            toPlayer.normalize();
            makeVector(&mVelocity, mAngle, mSpeed);
            mVelocity.y = 0.0f;
            f32 distanceX = mStartPosition.x - mPosition.x;
            f32 distanceZ = mStartPosition.z - mPosition.z;
            f32 distance = __builtin_sqrtf(distanceX * distanceX + distanceZ * distanceZ);
            if (distance > 0.0f) {
                f32 x16 = distance / 3.0f;
                if (x16 > 1.0f) x16 = 1.0f;
                f32 x17 = x16 * x16 - x16;
                f32 x18 = x16 * x16 - x17 * x16 * 2.0f;
                f32 startY = mStartPosition.y;
                mPosition.y = startY + (mPlayerHeight - startY) * (0.0f - x18 * 0.0f + x18 * 1.0f + (x17 * x16 - x17) * 0.5f + x17 * x16 * 0.0f);
            }
        }
    }
    if (moveAndCollide(&mCollisionOffset, 0xDDF, 0.3f) != 0) {
        if (mHasHitWall == 1) mStateMachine.change(cState_Delete);
        mHasHitWall = true;
    }
}

void ObjMediumGanonBallChild::executeDelete()
{
    mIsDead = true;
}

void ObjMediumGanonBallChild::exitAttack(s32 next)
{

}

void ObjMediumGanonBallChild::exitDelete(s32 next)
{

}

void ObjMediumGanonBallChild::enterAttack()
{
    mLifeTimer.mDuration = 0xB4;
    mLifeTimer.mRate = 0.0055555557f;
    mLifeTimer.mTime = 0;
    mSpeed = 0.22f;
    mSlowdownTimer.mDuration = 0x14;
    mSlowdownTimer.mRate = 0.05f;
    mSlowdownTimer.mTime = 0;
    makeVector(&mVelocity, mAngle, mSpeed);
    mVelocity.y = 0.0f;
    mIsTimeUp = 0;
}

void ObjMediumGanonBallChild::enterDelete()
{
    s32 effect[2];
    xlink::EventELink* id;
    xlink::EventELink* event = NULL;
    xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
    if (!effectUser) {
        id = event;
    } else {
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effectUser, "Break");
        event = ((xlink::HandleELink*)effect)->mEvent;
        id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
    }
    if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(&mPosition);
    sead::Color4f* color = &mColor;
    if (event && (u32)event->mId == (u32)(s32)id) {
        event->mColor[0] = color->r;
        event->mColor[1] = color->g;
        event->mColor[2] = color->b;
        color = (sead::Color4f*)(event->mFlags | 16);
        event->mFlags = (s32)color;
    }
}
