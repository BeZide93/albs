#include "Actor/Boss/EnemyDeguRock.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyDeguRock::executeFaint()
{
    playSE2(sead::SafeString("SE_EN_FAINT"), NULL);
    u32 duration = mFaintTimer.mDuration;
    u32 time = mFaintTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mFaintTimer.mTime = time;
    }
    if (time >= duration) mStateMachine.change(cState_FaintAfter);
}
