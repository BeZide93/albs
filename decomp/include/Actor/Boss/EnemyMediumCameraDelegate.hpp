#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CameraParam;
class EnemyMedium;

// Moves the camera while the boss gets angry.
// 0x10 bytes, as far as is known
class EnemyMediumCameraDelegate
{
public:
    EnemyMediumCameraDelegate() {}
    EnemyMediumCameraDelegate(EnemyMedium* owner, void (EnemyMedium::*function)(CameraParam*, sead::Vector3f*)) : mOwner(owner) { (void (EnemyMedium::*&)(CameraParam*, sead::Vector3f*))mFunction = function; }
    virtual void invoke(CameraParam* param, sead::Vector3f* at); // 0068BCD4 v00

    EnemyMedium* mOwner; // 4
    s32 mFunction[2]; // 8
};
