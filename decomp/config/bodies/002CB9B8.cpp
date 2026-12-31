s32 NpcGameRaceGoal::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    switch (branch) {
    case 0:
        if (sMiniGameMgr->mRaceLevel == 0 || sMiniGameMgr->mRaceLevel == 1) return sMiniGameMgr->mRaceLevel;
        return 2;
    case 1:
        if (sMiniGameMgr->mKind == cMiniGameKind_Race) return sMiniGameMgr->mIsRaceOver ? 2 : 0;
        if (sMiniGameMgr->mIsRaceOver) return 2;
        sMiniGameMgr->mIsRaceOver = true;
        return 1;
    case 2:
        return mHasRungBell == true;
    default:
        return 0;
    }
}
