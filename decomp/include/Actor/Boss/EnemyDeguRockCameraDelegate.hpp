#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CameraParam;
class EnemyDeguRock;

// 0x10 bytes, as far as is known
class EnemyDeguRockCameraDelegate
{
public:
    EnemyDeguRockCameraDelegate() {}
    EnemyDeguRockCameraDelegate(EnemyDeguRock* owner, void (EnemyDeguRock::*function)(CameraParam*, sead::Vector3f*)) : mOwner(owner) { (void (EnemyDeguRock::*&)(CameraParam*, sead::Vector3f*))mFunction = function; }
    virtual void invoke(CameraParam* param, sead::Vector3f* at); // 0068BE34 v00

    EnemyDeguRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
