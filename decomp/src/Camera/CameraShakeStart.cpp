#include "Camera/CameraShakeStart.hpp"

#include "Camera/CameraShake.hpp"
#include "Camera/CameraShakeWave.hpp"
#include "Camera/CameraShakeWaveStart.hpp"
#include "Camera/MainCamera.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern CameraShakeParam sCameraShakeParams[9];

void MainCamera::shake(s32 kind)
{
    mShake->start(kind);
}

// A shake in the same direction goes on when it is more important.
void CameraShake::start(s32 kind)
{
    u8 activeWaves = mActiveWaves;
    CameraShakeParam* param = &sCameraShakeParams[kind];
    s32 waveIndex = param->mIsVertical ? 0 : 1;
    s32 waveFlag = lsl(1, waveIndex);
    if ((activeWaves & waveFlag) == 0 || mWaves[waveIndex].mPriority <= param->mPriority) {
        CameraShakeWave* wave = &mWaves[waveIndex];
        wave->stop();
        wave->start(param);
        waveIndex = mActiveWaves | waveFlag;
        mActiveWaves = waveIndex;
    }
}

void CameraShake::stop()
{
    mActiveWaves = 0;
    for (s32 v = 0; v < 2; v++) {
        mWaves[v].stop();
    }
}
