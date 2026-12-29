void FlowPlayer::start(const sead::SafeString& label)
{
    mMessagePosition = 0;
    mStartNode = 0;
    mNodeIndex = 0;

    FlowFileEntry file;
    sMessageMgr->findFlowFile(&file, label);
    sead::FormatFixedSafeString<64> fileName("%s.msbf", file.mName->cstr());
    mFlowData = sGameResourceMgr->find(fileName, file.mArchive)->mRawData;
    if (createFlowchart(mFlowData, sMessageMgr->mFlowMgr->mHeap)) mHasFlowchart = true;

    mNextScene = -1;
    mIsSceneChangeRequested = false;
    mIsSceneChangeStarted = false;
    if (mFlowData != NULL && label.cstr() != NULL) {
        u16 node = LMS_GetEntryNodeByLabel(mFlowchart, label.cstr());
        mStartNode = node;
        mNodeIndex = node;
        mNode = (u32)mNodeNum > node ? LMS_GetNode(mFlowchart, node) : NULL;
    }
    mIsStarted = false;
}
