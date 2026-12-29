#include "Camera/TagTowerCamera.hpp"

#include "Camera/CameraMgr.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Types.hpp"

void MainCamera::setTowerCamera(TagTowerCamera* towerCamera)
{
    mStack->setTowerCamera(towerCamera);
}

bool TagTowerCamera::isInRange()
{
    return true;
}

void TagTowerCamera::calc()
{
    if ((mFlagNums[0] != 0 && !isFlagOn(0)) || isFlagOn(1) || (u32)mParamIndex >= 2) return;
    sCameraMgr->setTowerCamera(this);
}

TagTowerCamera::~TagTowerCamera()
{

}

void CameraMgr::setTowerCamera(TagTowerCamera* towerCamera)
{
    mCamera->setTowerCamera(towerCamera);
}
