#include "Camera/TagCameraVsGanon.hpp"

#include "Camera/CameraMgr.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void MainCamera::setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView)
{
    mStack->setVsGanon(index, center, keepsWallView);
}

void TagCameraVsGanon::calc()
{
    sCameraMgr->setVsGanon(mIndex, &mPosition, mKeepsWallView);
}

TagCameraVsGanon::~TagCameraVsGanon()
{
    sCameraMgr->setVsGanon(-1, &mPosition, false);
}

void CameraMgr::setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView)
{
    mCamera->setVsGanon(index, center, keepsWallView);
}
