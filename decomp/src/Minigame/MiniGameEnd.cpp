#include "Minigame/MiniGameEnd.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Minigame/MiniGameEnd.hpp"
#include "Minigame/MiniGameEndDelegate.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MiniGameMgr::end(MiniGameEnd reason)
{
    MiniGameKind kind = mKind;
    if (kind != cMiniGameKind_None) {
        s32 time = mTime;
        mLastTime = time;
        s32 timeLimit = mTimeLimit;
        if ((mTimeLimitHigh ^ (-1) | (-1) ^ timeLimit) == 0) {
            mLastTimeLeft = -1;
        } else {
            s32 timeLeft = timeLimit - time;
            if (timeLeft < 0) timeLeft = 0;
            mLastTimeLeft = timeLeft;
        }
        MiniGameEndDelegate* onEnd = &mEndDelegates[safeIndex(kind, 9)];
        onEnd->invoke(reason);
        mKind = cMiniGameKind_None;
        mTimeLimit = -1;
        mTimeLimitHigh = -1;
        mTime = 0;
        mFlags &= ~2;
        mLastEnd = reason;
    }
}
