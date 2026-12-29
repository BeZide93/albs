#include "Actor/Boss/EnemyMediumGanonCameraDelegate.hpp"

#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Camera/CameraParam.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EnemyMediumGanonCameraDelegate::invoke(CameraParam* param, sead::Vector3f* at)
{
    EnemyMediumGanon* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)param, (s32)at);
    }
}
