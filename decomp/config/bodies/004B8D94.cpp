extern s32 data_006CE278[];

static void setRoom(sead::PtrArrayImpl* array, s32 max, void** buffer)
{
    array->mPtrNum = 0;
    array->mPtrNumMax = 0;
    array->mPtrs = NULL;
    array->setBuffer(max, buffer);
}

DemoMgr::DemoMgr()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      mHeap(NULL),
      mWaitHeap(NULL),
      mResource(NULL),
      mEventReceiver(DemoMgrCalcDelegate(this, &DemoMgr::onEventCalc)),
      mName(""),
      mActorLightStart(0.0f, 0.0f, 0.0f),
      mActorLightEnd(0.0f, 0.0f, 0.0f),
      mActorLightFrameNum(0),
      mActorLightFrame(0),
      mIsActorLightFading(false),
      mState(2),
      mOffset(),
      mTotalFrame(0),
      mFrame(0),
      mActorNum(0),
      mPropNum(0),
      mPaintingNum(0),
      mNextCourse(-1),
      mNextStage(-1),
      mNextEntrance(-1),
      mMessageFrame(-1),
      mForceCullingFrame(2),
      mNumber(0),
      mMessageState(2),
      mIsPaused(false),
      mIsFinished(false),
      mIsSkipped(false),
      mIsScreenFading(false),
      mScreenColor(0.0f, 0.0f, 0.0f, 0.0f)
{
    // Link's painting is of a class of its own.
    *(const void**)&mLinkPainting = data_006CE278;
    unk16C0 = -1;

    setRoom(&mCommands, 512, mCommandBuffer);
    setRoom(&mWaitCommands, 40, mWaitCommandBuffer);

    mFogFade.mFrameNum = -1;
    mFogFade.mFrame = -1;
    (u32&)mFogFade.mStart = 0;
    (u32&)mFogFade.mEnd = 0;
    mFogFade.mIsActive = false;

    for (s32 i = 0; i < 16; i++) mActors[i] = NULL;
    for (s32 i = 0; i < 4; i++) mPaintings[i] = NULL;
}
