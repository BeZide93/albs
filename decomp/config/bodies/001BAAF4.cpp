extern s32 data_006F7BFC[];

void CourseInfo::exitCourse(s32 course)
{
    typedef void (sead::StrTreeMap::*ClearNode)(sead::StrTreeMapNode*);

    saveFlags(course);

    if (mStageOffsets.mWork != NULL) {
        sead::StrTreeMapDelegate clearNode;
        clearNode.unk0 = (s32)data_006F7BFC;
        clearNode.mObject = &mStageOffsets;
        (ClearNode&)clearNode.mFunction = (ClearNode)&sead::StrTreeMap::onClearNode_00687588;
        if (mStageOffsets.mRoot != NULL) mStageOffsets.mRoot->callForEach_00688160(&clearNode);
        mStageOffsets.mSize = 0;
        mStageOffsets.mRoot = NULL;

        // All nodes are free again.
        StageOffsetMapNode* nodes = (StageOffsetMapNode*)mStageOffsets.mWork;
        s32 last = mStageOffsets.mCapacity - 1;
        mStageOffsets.mFreeNodes = (sead::StrTreeMapNode*)nodes;
        for (s32 i = 0; i < last; i++) *(StageOffsetMapNode**)&nodes[i] = &nodes[i + 1];
        *(StageOffsetMapNode**)&nodes[last] = NULL;

        deleteArray(nodes);
        mStageOffsets.mCapacity = 0;
        mStageOffsets.mFreeNodes = NULL;
        mStageOffsets.mWork = NULL;
    }

    if (mIcons.mIcons != NULL) {
        deleteArray(mIcons.mIcons);
        mIcons.mIcons = NULL;
        mIcons.mNum = 0;
    }
    if (mOtherWorldIcons.mIcons != NULL) {
        deleteArray(mOtherWorldIcons.mIcons);
        mOtherWorldIcons.mIcons = NULL;
        mOtherWorldIcons.mNum = 0;
    }
    if (mClips != NULL) {
        deleteArray(mClips);
        mClips = NULL;
        mClipNum = 0;
    }
    if (mKinStaNums != NULL) {
        deleteArray(mKinStaNums);
        mKinStaNums = NULL;
        mAreaNum = 0;
    }
}
