#include "Actor/Enemy/EnemyTainonBase.hpp"
#include "Types.hpp"

void EnemyTainonBase::executeAwake()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        if ((s32)((s32)time + 1) != 0) {
            mEnemyFlags |= 0x30;
            setMoveKind(0);
        }
    }
    u32 time2 = mTimer.mTime;
    f32 shadowScale = (f32)(u32)time2 * 0.1f;
    if (time2 >= mTimer.mDuration || shadowScale > 1.0f) shadowScale = 1.0f;
    mShadowScale = shadowScale;
    if (isAnimEnd()) mStateMachine.change(cState_Move);
}

void EnemyTainonBase::enterDie()
{
    die(-1);
}
