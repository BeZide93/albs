#include "Minigame/GiriGiriTalker.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Seconds after the time that the challenge gave; the extra time lies behind it.
s32 MiniGameMgr::getGiriGiriSecondsOver()
{
    s32 result;
    if (mLastTimeLeft == -1) {
        result = 0;
    } else {
        f32 seconds = (f32)(u32)(mLastTime - mGiriGiriTime) * 0.016666668f;
        if (0.0f > seconds) seconds = 0.0f;
        result = (s16)toInt(seconds);
    }
    return result;
}

s32 MiniGameMgr::getGiriGiriTimeCentisecondsPart()
{
    s32 result;
    if (mLastTimeLeft == -1) {
        result = 0;
    } else {
        f32 centiseconds = 0.0f;
        f32 exactCentiseconds = (f32)(u32)(mLastTime - mGiriGiriTime) * 0.016666668f * 100.0f;
        if (!(centiseconds > exactCentiseconds)) centiseconds = exactCentiseconds;
        s32 roundedCentiseconds = toInt(centiseconds);
        if ((f32)roundedCentiseconds != centiseconds && 0.0f <= centiseconds) roundedCentiseconds++;
        s32 v3 = (s32)(((s64)0x51EB851F * roundedCentiseconds) >> 32);
        result = (s16)(roundedCentiseconds + (((v3 >> 5) - (v3 >> 0x1F)) * (-0x19) << 2));
    }
    return result;
}

s32 GiriGiriTalker::getNumber0()
{
    return mRecord;
}

s32 GiriGiriTalker::getNumber1()
{
    return sMiniGameMgr->getGiriGiriSecondsOver();
}

s32 GiriGiriTalker::getNumber2()
{
    return sMiniGameMgr->getGiriGiriTimeCentisecondsPart();
}
