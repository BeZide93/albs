#include "Camera/CameraStackGanon.hpp"

#include "Camera/CameraController.hpp"
#include "Camera/CameraStack.hpp"
#include "Math/Vector.hpp"

void CameraStack::setGanonPosition(sead::Vector3f* position)
{
    CameraController* top = mTop;
    top->setGanonPosition(position);
}
