#include "Actor/Object/ObjTurtleWallStates.hpp"

#include "Actor/AnimatorNames.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjTurtleWall.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void ObjTurtleWall::onFlowStart()
{
    mMessageEvent.mFlowPlayer.startCamera(&mPosition, 0, &mMessageEvent.mFlowPlayer.mCameraRequest);
}

void ObjTurtleWall::executeBrokeOut()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 modelScale = 0.29999995f * (mPosition.y - mBaseY - 0.0f) / 3.0f + 1.0f;
    mModelScale = modelScale;
    if (modelScale < 1.0f) {
        modelScale = 1.0f;
    } else if (modelScale > 1.3f) {
        modelScale = 1.3f;
    }
    mModelScale = modelScale;
    mVelocity.y -= 0.015f;
    f32 x2 = mVelocity.x;
    mVelocity.x = x2 + -x2 * 0.0001f;
    f32 z = mVelocity.z;
    mVelocity.z = z + -z * 0.0001f;
    EaseOutAngle* turnEase = mTurnEase;
    turnEase->mValue = stepEaseOut(&turnEase->mProgress, turnEase->mFrom, turnEase->mTo, turnEase->mStep);
    mAngleX = mTurnEase->getAngle();
    mPosition.setAdd(mPosition, mVelocity);
    if ((s32)mStateMachine.mTimer > 0x19) {
        f32 radius = mShape->mRadius;
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        mContactNormal.x = 0.0f;
        mContactNormal.y = 0.0f;
        mContactNormal.z = 0.0f;
        moveAndCollide(&vector, 0xD9F, radius);
        mPosition.setAdd(mPosition, mGroundMove);
        if (!isOnWall()) {
            if (touchesWater() || isOnGround()) mStateMachine.change(cState_FallWater);
        } else {
            if (isOnGround()) mVelocity.y = -0.015f;
            vector2 = mLastNormal;
            vector2.y = 0.0f;
            vector2.normalize();
            f32 x26 = vector2.z * 0.01f;
            mVelocity.x = vector2.x * 0.01f;
            mVelocity.z = x26;
        }
    }
}

void ObjTurtleWall::enterFall()
{
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = -0.175f;
}

void ObjTurtleWall::enterStop()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsPlayerBehind = false;
}

void ObjTurtleWall::enterWait()
{

}

void ObjTurtleWall::executeFallWater()
{
    f32 modelScale = mModelScale;
    mModelScale = modelScale + (0.8f - modelScale) * 0.1f;
    mPosition.y -= 0.2f;
    if ((s32)mStateMachine.mTimer <= 0x14) return;
    mStateMachine.change(cState_StartEvent);
}

void ObjTurtleWall::executeGoUpWater()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        AnimRequest animRequest(5, 6, false);
        mAnimator->play(&animRequest);
        mIsFlowEventDone = true;
    }
}

void ObjTurtleWall::enterErase()
{
    mIsDead = true;
}

void ObjTurtleWall::executeStartEvent()
{

}
