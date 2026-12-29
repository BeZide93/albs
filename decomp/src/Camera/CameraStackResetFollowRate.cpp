#include "Camera/CameraController.hpp"
#include "Camera/CameraControllerBuffer.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/PlayerCamera.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_00726C28;

void CameraStack::resetFollowRate()
{
    s32 num = mNum;
    s32 index = num - 1;
    if (num - 1 >= 0) {
        do {
            CameraControllerBuffer* controller = &mControllerBuffer[index];
            num = data_00726C28;
            controller = (CameraControllerBuffer*)sead::DynamicCast<PlayerCamera>((CameraController*)controller);
            if (controller) field<f32>(controller, 0x108) = 0.0f;
            index--;
        } while (index >= 0);
    }
}
