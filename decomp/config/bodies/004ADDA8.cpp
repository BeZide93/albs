extern s32 data_006F7BF0[];

void MessageMgr::exitCourse()
{
    typedef void (sead::StrTreeMap::*ClearNode)(sead::StrTreeMapNode*);

    if (mCourseMessageFiles.mWork == NULL) return;

    sead::StrTreeMapDelegate clearNode;
    clearNode.unk0 = (s32)data_006F7BF0;
    clearNode.mObject = &mCourseMessageFiles;
    (ClearNode&)clearNode.mFunction = (ClearNode)&sead::StrTreeMap::onClearNode;
    if (mCourseMessageFiles.mRoot != NULL) mCourseMessageFiles.mRoot->callForEach(&clearNode);
    mCourseMessageFiles.mSize = 0;
    mCourseMessageFiles.mRoot = NULL;

    // All nodes are free again.
    MessageFileMapNode* nodes = (MessageFileMapNode*)mCourseMessageFiles.mWork;
    s32 last = mCourseMessageFiles.mCapacity - 1;
    mCourseMessageFiles.mFreeNodes = (sead::StrTreeMapNode*)nodes;
    for (s32 i = 0; i < last; i++) *(MessageFileMapNode**)&nodes[i] = &nodes[i + 1];
    *(MessageFileMapNode**)&nodes[last] = NULL;

    deleteArray(nodes);
    mCourseMessageFiles.mCapacity = 0;
    mCourseMessageFiles.mFreeNodes = NULL;
    mCourseMessageFiles.mWork = NULL;
}
