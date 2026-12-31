#include "Actor/Enemy/EnemyIronBall.hpp"
#include "Types.hpp"

void EnemyIronBall::executeErase()
{
    f32 progress;
    u32 duration = mEraseTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mEraseTimer.mTime;
        if ((s32)time != 0) {
            progress = duration <= time ? 1.0f : (f32)(u32)time * mEraseTimer.mRate;
            goto L10;
        }
    }
    progress = 0.0f;
L10:;
    f32 scale = (1.0f - progress) * mNormalScale;
    mModelScale.x = scale;
    mModelScale.y = scale;
    mModelScale.z = scale;
    u32 time2 = mEraseTimer.mTime;
    if (time2 < mEraseTimer.mDuration) {
        mEraseTimer.mTime = (s32)time2 + 1;
        return;
    }
    vanish(0);
}
