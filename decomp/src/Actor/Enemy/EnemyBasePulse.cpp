#include "Actor/Enemy/EnemyBasePulse.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Types.hpp"

void EnemyBase::setPulseFrames(u8 rise, u8 fall, u8 pause)
{
    if (rise == 0) rise = 0xA;
    mPulseRiseFrames = rise;
    if (fall == 0) {
        mPulseFallFrames = 0x14;
    } else {
        mPulseFallFrames = fall;
    }
    if (pause == 0) {
        mPulsePauseFrames = 0x28;
    } else {
        mPulsePauseFrames = pause;
    }
}
