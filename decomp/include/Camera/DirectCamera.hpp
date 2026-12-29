#pragma once

#include "Camera/CameraWorldToCamera.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace sead { class DirectCamera; }

// 0x64 bytes, as far as is known
class sead::DirectCamera : public sead::Camera
{
public:
    SEAD_RTTI_OVERRIDE(sead::DirectCamera, sead::Camera);
    virtual void doUpdateMatrix(sead::Matrix34f* matrix); // 0057D9FC v10

    sead::Matrix34f mDirectMatrix; // 34
};
