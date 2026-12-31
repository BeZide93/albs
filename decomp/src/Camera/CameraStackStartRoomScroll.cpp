#include "Camera/CameraStackStartRoomScroll.hpp"

#include "Camera/CameraController.hpp"
#include "Camera/CameraStack.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void CameraStack::startRoomScroll(sead::Vector3f* outAt, s32* outAngleY)
{
    CameraController* top = mTop;
    top->startRoomScroll(outAt, outAngleY);
}
