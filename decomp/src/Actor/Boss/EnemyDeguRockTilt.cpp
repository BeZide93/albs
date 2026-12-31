#include "Actor/Boss/EnemyDeguRockJointCallback.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void EnemyDeguRockJointCallback::updateTilt(s32 direction)
{
    u32 time = mTiltTimer.mTime;
    u32 duration = mTiltTimer.mDuration;
    if (time < duration) {
        s32 tiltCurve = mTiltCurve;
        if (tiltCurve == 0) {
            approachIn(&mTilt, mTargetTilt, duration - time);
        } else if (tiltCurve == 1) {
            hermiteAngle(&mTilt, mStartTilt, mTargetTilt, 1.0f, 0.0f, (s32)duration == 0 || (s32)time == 0 ? 0.0f : (f32)(u32)time * mTiltTimer.mRate);
        }
    }
    u32 time2 = mTiltTimer.mTime;
    if (time2 < mTiltTimer.mDuration) mTiltTimer.mTime = (s32)time2 + 1;
    mTiltDirection = direction;
}
