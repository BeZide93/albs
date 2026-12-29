#include "Camera/CameraControllerBuffer.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/TagTowerCamera.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CameraStack::setTowerCamera(TagTowerCamera* towerCamera)
{
    s32 num = mNum;
    s32 index = num - 1;
    if (num - 1 >= 0) {
        do {
            CameraControllerBuffer* controller = &mControllerBuffer[index];
            if (controller) vcall<void>(controller, 0x34, (s32)towerCamera);
            index--;
        } while (index >= 0);
    }
}
