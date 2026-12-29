static RailPoint* pointOf(const Rail* rail, s32 index)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(index) : NULL;
}

AreaEventTalkEpilogue::AreaEventTalkEpilogue(ActorParam* param)
    : AreaEventTalk(param),
      mCameraRequest(0),
      mCameraStart(sead::Vector3f::zero),
      mCameraEnd(sead::Vector3f::zero),
      mCameraTarget(sead::Vector3f::zero),
      mSwordStep(0),
      mSwordPlacementId(-1),
      mSavedSwordLevel(sPlayerMgr->getItemLevel(cItem_Sword)),
      mSavedShieldLevel(sPlayerMgr->getItemLevel(cItem_Shield)),
      mSavedClothesLevel(sPlayerMgr->getItemLevel(cItem_Clothes)),
      mCameraTimer(240, 1.0f),
      mSwordTimer(865, 1.0f),
      unkB74(0xFFFF),
      mFade(3),
      mHasCameraStarted(false),
      mIsPlayRecordWanted(false),
      mIsWithNpcs(false)
{
    sPlayerMgr->setItemLevel(cItem_Sword, 3);
    sPlayerMgr->setItemLevel(cItem_Clothes, 2);
    sPlayerMgr->setItemLevel(cItem_Shield, 0);
    mFade.start(1, 240, 240, cColorFadeColor_Black, 3, true);
    mBranchDelegate = AreaEventTalkEpilogueBranchDelegate(this, &AreaEventTalkEpilogue::checkBranch);
    mEventDelegate = AreaEventTalkEpilogueEventDelegate(this, &AreaEventTalkEpilogue::handleEvent);
    mAreaTalkEvent.mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
    mAreaTalkEvent.mFlowPlayer.mEventHandler = &mEventDelegate;
    sPlayerMgr->setHeldItemRaised(false);
    if (sStageMgr != NULL && sStageMgr->mLocation.mCourse == cCourse_FieldLight && sStageMgr->mLocation.mStage == 0x2B) mIsWithNpcs = true;

    s32 railNumber = param->mRails[0];
    if (railNumber >= 0) {
        Rail* rail = sMapMgr->hasRails() ? ((sead::PtrArray<Rail>*)sMapMgr->getRails())->at(railNumber) : NULL;
        mCameraStart = pointOf(rail, 0)->mPosition;
        mCameraEnd = pointOf(rail, 1)->mPosition;
        mCameraTarget = mCameraStart;
    }
}
