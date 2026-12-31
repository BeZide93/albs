#include "Actor/Actor.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void EnemyDeguRock::enterOpeningStart()
{
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 x = at->x;
    f32 y = at->y;
    mCameraAt.z = at->z;
    mCameraAt.x = x;
    mCameraAt.y = y;
    mCameraStartAngle = 0;
    mCameraAngleOffset = 0;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mCameraDelegate;
    mEvent.startEntry(-1, -1);
    mEvent.setActorsActive(cActorId_584);
    mModelOffset.y = -2.5f;
    mPosition.y = -6.0f;
}

void EnemyDeguRock::enterPrepareFaint()
{
    mTargetWaveSize = 0;
    mTargetNeckStretch = 0.0f;
    disableAttack();
    playAnim(0x1A, 0xA, 0);
}

void EnemyDeguRock::enterStraightStep()
{
    sead::Vector3f step;
    sead::Vector3f offset;
    f32 x;
    playAnim(0xE, 1, 0);
    offset.setSub(*Actor::getPlayerPosition(), mPosition);
    f32 z = offset.z;
    step.x = offset.x;
    step.z = z;
    step.y = 0.0f;
    step.normalize();
    step.setMul(step, 2.5f);
    step.setDiv(step, 28.0f);
    mVelocity.x = step.x;
    mVelocity.z = step.z;
    mVelocity.y = getGroundVelocityY();
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mStepLookPosition.x = playerPosition->x;
    mStepLookPosition.y = playerPosition->y;
    mStepLookPosition.z = playerPosition->z;
}

void EnemyDeguRock::enterWalkToPlayer()
{
    mWalkSpeed = 0.04f;
    mJointCallback.mLooksAtPlayer = true;
    mTargetNeckStretch = 0.0f;
    playAnim(0xB, 0xA, 0);
    s8 prevState = mStateMachine.mPrevState;
    if (prevState != 0x21 && prevState != 0x22 && prevState != 0x23) {
        mWalkTimer.mDuration = 0x168;
        mWalkTimer.mRate = 0.0027777778f;
        mWalkTimer.mTime = 0;
        mPlayerFrontFrames = 0;
        mPlayerBehindFrames = 0;
        mPlayerNearFrames = 0;
        mPlayerBesideFrames = 0;
        mPlayerFrontSideFrames = 0;
        unkC1E = 0;
    }
}
