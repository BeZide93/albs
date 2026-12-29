#include "Actor/Enemy/EnemyCoppi.hpp"
#include "Actor/Enemy/EnemyCoppiShootState.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Types.hpp"

void CameraAnimPlayer::stop()
{
    f32 x;
    MainCamera* camera = sCameraMgr->mCamera;
    if (camera) {
        camera->mLookAtCamera.mUp.x = 0.0f;
        camera->mLookAtCamera.mUp.y = 1.0f;
        camera->mLookAtCamera.mUp.z = 0.0f;
        camera->mLookAtCamera.mUp.normalize();
    }
    mRequest.~CameraRequest();
    mIsStarted = false;
    mAnimation = NULL;
}

void EnemyCoppi::enterWalk()
{
    f32 x;
    playAnim(0, -1, 0);
    mStickX = 0.0f;
    mStickZ = 0.0f;
    mShootState = cEnemyCoppiShootState_Ready;
    mTargetAngle = mAngle;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
}

void EnemyCoppi::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Walk) return;
    mStateMachine.change(mLife <= 0 ? 2 : 0);
}

void EnemyCoppi::enterReaction()
{
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
}
