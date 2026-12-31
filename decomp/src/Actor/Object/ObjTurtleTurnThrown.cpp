#include "Actor/Object/ObjTurtleTurnThrown.hpp"

#include "Actor/Object/ObjTurtleTurn.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Rises from the water for 0, dives for 1; true once that is done.
bool ObjTurtleTurn::onFlowEvent(s32 kind)
{
    s32 isDone;
    if (kind == 0) {
        if ((u8)mStateMachine.mState != cState_GoUpWater) {
            mStateMachine.change(cState_GoUpWater);
            mIsFlowEventDone = false;
            return false;
        }
        if (!mIsFlowEventDone) return false;
        isDone = 1;
    } else {
        if (kind != 1) return false;
        if ((u8)mStateMachine.mState != cState_GoDownWater) {
            mStateMachine.change(cState_GoDownWater);
            mIsFlowEventDone = false;
            return false;
        }
        if (!mIsFlowEventDone) return false;
        mStateMachine.change(cState_ParentChase);
        isDone = 1;
    }
    return isDone;
}

void ObjTurtleTurn::executeLifted()
{
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer > 0x2D) mPosition.y += 0.1f;
    if ((s32)timer != 0x3C) return;
    mStateMachine.change(cState_Thrown);
}

void ObjTurtleTurn::executeThrown()
{
    sead::Vector3f offset;
    f32 fallVelocityY = mVelocity.y - 0.0125f;
    f32 x2 = -0.8f;
    if (x2 < fallVelocityY) x2 = fallVelocityY;
    mVelocity.y = x2;
    mVelocity.x *= 0.99f;
    mVelocity.z *= 0.99f;
    mPosition.setAdd(mPosition, mVelocity);
    f32 modelScale = 1.0f;
    f32 scaleBits = 0.25f * (mPosition.y - mBaseY - 0.0f) / 2.0f + modelScale;
    if (scaleBits > 1.0f) modelScale = scaleBits;
    mModelScale = scaleBits;
    mModelScale = modelScale;
    if ((s32)mStateMachine.mTimer >= 0xF) {
        f32 radius = mShape->mRadius;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        moveAndCollide(&offset, 0xD9F, radius);
        if (!touchesWater()) {
            if (!isOnGround()) return;
        } else if (!isInWater()) {
            playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), NULL);
        }
        mStateMachine.change(cState_FallWater);
    }
}
