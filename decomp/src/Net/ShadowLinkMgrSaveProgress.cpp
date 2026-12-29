#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ShadowLinkMgr::saveProgress(ShadowLinkProgressSaveData* out)
{
    out->mWinStreak = mWinStreak;
    out->mWinNum = mWinNum;
    out->mPlayTime = mPlayTime;
    copy<2>((void*)out->mMedals, (void*)mMedals);
    u32 visitedRooms2 = mVisitedRooms[0];
    u32 visitedRooms3 = mVisitedRooms[1];
    u32 visitedRooms = mVisitedRooms[2];
    out->mVisitedRooms[3] = mVisitedRooms[3];
    out->mVisitedRooms[0] = visitedRooms2;
    out->mVisitedRooms[1] = visitedRooms3;
    out->mVisitedRooms[2] = visitedRooms;
}
