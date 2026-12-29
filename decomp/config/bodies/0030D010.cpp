FlowPlayer::~FlowPlayer()
{
    mStartCameraRequest.end();
    mCameraRequest.end();
    if (sMessageMgr != NULL && sMessageMgr->mFlowMgr != NULL) {
        if (sMessageMgr->mFlowMgr->mPlayer == this) sMessageMgr->mFlowMgr->mPlayer = NULL;
        if (mHasFlowchart && sMessageMgr->mFlowMgr->unk18 == 0) {
            destroyFlowchart();
            mHasFlowchart = false;
        }
    }
    mSpeaker = NULL;
    mMainTalker = NULL;
    mEventTalker = NULL;
}
