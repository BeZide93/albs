#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void EnemyShadowLink::turnToCamera()
{
    s32 angleY = 0;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        MainCamera* camera = sCameraMgr2->mCamera;
        if (camera) angleY = camera->mAngleY;
    }
    approach(&mAngle, angleY, 0.125f);
}
