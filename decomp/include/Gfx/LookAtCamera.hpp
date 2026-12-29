#pragma once

#include "Camera/CameraWorldToCamera.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class LookAtCamera; }

// Nintendo's sead::LookAtCamera: a camera at one place that looks at another.
// 0x58 bytes, as far as is known
class sead::LookAtCamera : public sead::Camera
{
public:
    LookAtCamera() {}
    SEAD_RTTI_OVERRIDE(sead::LookAtCamera, sead::Camera);
    LookAtCamera(sead::Vector3f* position, sead::Vector3f* at, sead::Vector3f* up); // 0048C028
    virtual void doUpdateMatrix(sead::Matrix34f* matrix); // 0057DAC0 v10

    sead::Vector3f mPosition; // 34
    sead::Vector3f mAt; // 40
    sead::Vector3f mUp; // 4C
};
