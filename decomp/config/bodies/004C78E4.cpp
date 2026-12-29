ShadowLinkMgr::ShadowLinkMgr()
    : mIcons(new CrossIcons()),
      mCrossMgr(new CrossMgr(this, mIcons, false)),
      mOpponent(NULL),
      mWinNum(0),
      mWinStreak(0),
      mReceivedNum(0),
      mMadeUpNum(0),
      mNewNum(0),
      mPlayTime(0),
      mIsLoading(false),
      mNeedsLoad(true),
      mIsReceiving(false),
      mNeedsReceive(false),
      mNeedsSave(false),
      mReceiveTimer(0),
      mRegisterState(cShadowLinkRegisterState_Ready),
      mSaveEntrance(0),
      mPractice(cShadowLinkPractice_None),
      mBattle(NULL)
{
    for (s32 i = 0; i < 2; i++) mMedals[i] = 0;
    for (s32 i = 0; i < 4; i++) mVisitedRooms[i] = 0;
}
