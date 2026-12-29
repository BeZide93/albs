#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void FlowEvent::executeNormal()
{

}

void FlowEvent::executeCameraMove()
{
    sead::Vector3f target;
    s32 isDone;
    f32 x;
    f32 y;
    Actor* actor = sActorMgr->mTable.findById(mCameraActorId);
    Actor* actor2 = sead::IsDerivedFrom<Actor>(actor) ? actor : NULL;
    if (!actor2) {
        isDone = 1;
    } else {
        s32 hasArrived = mCameraTarget.x == actor2->mPosition.x && mCameraTarget.y == actor2->mPosition.y && mCameraTarget.z == actor2->mPosition.z ? 1 : 0;
        chaseRate(&mCameraTarget, actor2->mPosition, 0.05f, 0.02f, 3.40282347e38f);
        f32 x5 = mCameraTarget.x;
        y = mCameraTarget.y;
        f32 x6 = mCameraTarget.z;
        target.x = x5;
        target.y = y;
        target.x = x5 + mTargetOffsetX;
        target.z = x6 + mTargetOffsetZ;
        MainCamera* camera = sCameraMgr->mCamera;
        camera->updateMove(&mCameraRequest, &target, &mCameraParam);
        isDone = hasArrived & (u32)camera->mBlendFrames >> 0x1F;
    }
    mIsStateDone = isDone;
}
