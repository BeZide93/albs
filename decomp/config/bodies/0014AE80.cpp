SceneMgr::SceneMgr()
    : mFrame(0),
      mRootTask(NULL),
      mTaskMgr(NULL),
      mFramework(NULL),
      mVSyncsPerFrame(1),
      mIsStereoDisplay(false),
      mIsPaused(false),
      mIsJustUnpaused(false),
      mIsStageChanging(true),
      mSceneKind((SceneKind)-2),
      mScene(NULL),
      mLoadThread(NULL),
      mSaveThread(NULL),
      mGameCoinThread(NULL),
      mProfanityFilterWork(new u8[0x10000])
{
    mSceneCreatedSlot.mSelf = &mSceneCreatedSlot;
    mSceneCreatedSlot.mList = NULL;
    mSceneCreatedSlot.mIsConnected = false;
    mSceneCreatedSlot.mDefaultDelegate.mOwner = this;
    (void (SceneMgr::*&)(sead::TaskBase*))mSceneCreatedSlot.mDefaultDelegate.mFunction = &SceneMgr::onSceneCreated;
    mSceneCreatedSlot.mDelegate = &mSceneCreatedSlot.mDefaultDelegate;

    mAssertSlot.mSelf = &mAssertSlot;
    mAssertSlot.mList = NULL;
    mAssertSlot.mIsConnected = false;
    mAssertSlot.mDefaultDelegate.mOwner = this;
    (void (SceneMgr::*&)())mAssertSlot.mDefaultDelegate.mFunction = &SceneMgr::onAssert;
    mAssertSlot.mDelegate = &mAssertSlot.mDefaultDelegate;
    sead::AssertConfig::registerCallback(&mAssertSlot);
}
