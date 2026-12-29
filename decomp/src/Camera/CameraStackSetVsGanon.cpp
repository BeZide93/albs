#include "Camera/CameraStackSetVsGanon.hpp"

#include "Camera/CameraController.hpp"
#include "Camera/CameraStack.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void CameraStack::setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView)
{
    CameraController* top = mTop;
    top->setVsGanon(index, center, keepsWallView);
}
