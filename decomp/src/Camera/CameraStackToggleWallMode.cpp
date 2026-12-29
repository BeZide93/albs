#include "Camera/CameraController.hpp"
#include "Camera/CameraControllerBuffer.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCamera.hpp"
#include "Types.hpp"

void MainCamera::toggleWallMode()
{
    mStack->toggleWallMode();
}

void CameraStack::toggleWallMode()
{
    s32 num = mNum;
    s32 index = num - 1;
    if (num - 1 >= 0) {
        do {
            CameraControllerBuffer* controller = &mControllerBuffer[index];
            CameraControllerBuffer* cameraControllerBuffer2 = controller;
            controller = (CameraControllerBuffer*)sead::DynamicCast<PlayerCamera>((CameraController*)controller);
            CameraControllerBuffer* playerCamera = controller;
            if (playerCamera) ((PlayerCamera*)playerCamera)->toggleWallMode();
            index--;
        } while (index >= 0);
    }
}
