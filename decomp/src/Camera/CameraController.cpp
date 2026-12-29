#include "Camera/CameraController.hpp"

#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Camera/CameraStackView.hpp"
#include "Camera/TagTowerCamera.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void CameraController::hold()
{

}

void CameraController::release()
{

}

void CameraController::setTowerCamera(TagTowerCamera* towerCamera)
{

}

void CameraController::setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView)
{

}

void CameraController::setVsGanonAddDistance(f32 distance)
{

}

void CameraController::setGanonPosition(sead::Vector3f* position)
{

}

void CameraController::resume()
{

}

void CameraController::calc(CameraView* view, PlayerCameraInfo* player)
{
    mBlendRate = 0.0f;
}

CameraController::CameraController(s32* id)
{
    mId = *id;
    mAngleX = 0;
    mAngleY = 0;
    mBlendAt = *&sead::Vector3f::zero;
    mBlendRate = 0.0f;
}

void CameraController::end()
{

}

f32 CameraController::getDistance()
{
    return -1.0f;
}
