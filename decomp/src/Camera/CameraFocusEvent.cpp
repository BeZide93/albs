#include "Camera/CameraFocusEvent.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool CameraFocusEvent::requestWithCamera(sead::Vector3f* target, CameraParam* param, bool canInterrupt)
{
    f32 x;
    f32 y = target->y;
    f32 z = target->z;
    mTarget.x = target->x;
    mTarget.y = y;
    mTarget.z = z;
    return CameraEvent::requestWithCamera(target, param, canInterrupt);
}

bool CameraFocusEvent::requestWithoutCamera(bool canInterrupt)
{
    return CameraEvent::requestWithoutCamera(canInterrupt);
}

void CameraFocusEvent::stopPlayer()
{
    sPlayerMgr->clearPlayerActiveInEvents();
    mStopsPlayer = true;
}

void CameraFocusEvent::releasePlayer()
{
    sPlayerMgr->setPlayerActiveInEvents();
    mStopsPlayer = false;
}

void CameraFocusEvent::suspend()
{
    if (!mStopsPlayer) return;
    sPlayerMgr->setPlayerActiveInEvents();
}

void CameraFocusEvent::cancel()
{
    if (mStopsPlayer) sPlayerMgr->clearPlayerActiveInEvents();
    CameraEvent::cancel();
}

bool CameraFocusEvent::calc()
{
    if (mIsTargetMoving) sCameraMgr->mCamera->updateMove(&mCameraRequest, &mTarget, &mCameraParam);
    return CameraEvent::calc();
}

void CameraFocusEvent::resume()
{
    if (!mStopsPlayer) return;
    sPlayerMgr->clearPlayerActiveInEvents();
}

CameraFocusEvent::CameraFocusEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear)
    : CameraEvent(sEmptyString, actorId, priority, endsOnClear)
{
    mActiveActorId = 0;
    mIsTargetMoving = false;
    mStopsPlayer = false;
}

CameraFocusEvent::~CameraFocusEvent()
{

}

bool CameraFocusEvent::isActorActive(ActorBase* actor)
{
    s32 v4;
    if (!ActorEvent::isActorActive(actor)) {
        s32 activeActorId = mActiveActorId;
        s32 v2 = activeActorId;
        s32 v3 = 0;
        if (v2 != v3) {
            v2 = activeActorId;
            v3 = actor->mId;
            if (v2 == v3) goto LF;
        }
        v4 = actor->mFlags & 4;
        if (v4 == 0) return v4;
    }
LF:;
    v4 = 1;
    return v4;
}
