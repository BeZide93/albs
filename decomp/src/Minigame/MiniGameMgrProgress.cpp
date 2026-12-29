#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 MiniGameMgr::getProgress()
{
    f32 x = 0.0f;
    MiniGameKind kind = mKind;
    if (kind != cMiniGameKind_None) {
        s32 timeLimit = mTimeLimit;
        s32 timeLimitHigh = mTimeLimitHigh;
        if (((-1) ^ timeLimit | (-1) ^ timeLimitHigh) != 0) {
            f32 x2 = x;
            x = (f32)(u32)mTime / flt(__aeabi_l2f(join(timeLimit, timeLimitHigh)));
            if (x2 > x) {
                x = x2;
            } else if (x > 1.0f) {
                x = 1.0f;
            }
        }
    }
    return x;
}
