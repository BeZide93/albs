#pragma once

#include "Camera/CameraController.hpp"
#include "Camera/CameraParam.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CameraView;
class PlayerCameraInfo;

// The camera that somebody asked for with a CameraRequest: looks at a target from the angles and the distance of its parameters.
// 0x60 bytes, as far as is known
class RequestedCamera : public CameraController
{
public:
    SEAD_RTTI_OVERRIDE(RequestedCamera, CameraController);
    RequestedCamera(s32* id, sead::Vector3f* target, CameraParam* param, f32 distance, f32 addDistance, f32* levelDistance, s32 addAngleX); // 002E1A5C
    virtual void end(); // 002615B4 v08
    virtual void calc(CameraView* view, PlayerCameraInfo* player); // 002E19EC v10
    virtual void resume(); // 0026155C v14
    virtual void startRoomScroll(sead::Vector3f* outAt, s32* outAngleY); // 002E19E8 v20
    void updateMove(sead::Vector3f* target, CameraParam* param); // 002E1904

    sead::Vector3f mTarget; // 20
    CameraParam mParam; // 2C
    f32 mBaseDistance; // 58
    f32 mBaseLevelDistance; // 5C
};
