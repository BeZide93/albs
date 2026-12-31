#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CameraParam;
class EnemyMediumGanon;

// 0x10 bytes, as far as is known
class EnemyMediumGanonCameraDelegate
{
public:
    EnemyMediumGanonCameraDelegate() {}
    EnemyMediumGanonCameraDelegate(EnemyMediumGanon* owner, void (EnemyMediumGanon::*function)(CameraParam*, sead::Vector3f*)) : mOwner(owner) { (void (EnemyMediumGanon::*&)(CameraParam*, sead::Vector3f*))mFunction = function; }
    virtual void invoke(CameraParam* param, sead::Vector3f* at); // 0068C09C v00

    EnemyMediumGanon* mOwner; // 4
    s32 mFunction[2]; // 8
};
