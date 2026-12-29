SRCRecordListWindow::SRCRecordListWindow()
    : LayoutWindow(1), mIndexWindow(0)
{
    mStateMachine.mOwner = NULL;
    mList = NULL;
    mArrowT = NULL;
    mArrowB = NULL;
    mPressedArrow = NULL;
    copy<2>((void*)mScrollFunction, (void*)data_006A581C);
    sAreTextCommandsDynamic = true;
    mIndexWindow.init(sSRCRecordListIndexWindowName, NULL);
    AnimLayout* indexLayout = mIndexWindow.mLayout;
    SRCRecordTextSearcher searcher;
    init(sSRCRecordListWindowName, &searcher);
    AnimLayout* listLayout = mLayout;
    indexLayout->createTracks(5);
    listLayout->createTracks(4);
    for (s32 i = 0; i < 2; i++) {
        sead::SafeString* animName = &sSRCRecordListScrollTAnimNames[i];
        indexLayout->addTrack(i + 3, *animName, NULL);
        listLayout->addTrack(i + 2, *animName, NULL);
    }
    mList = new SRCRecordList(indexLayout, listLayout, this);
    void* upArrow = operator new(0x6C);
    void* upArrowMemory = upArrow;
    if (upArrowMemory) {
        new (upArrowMemory) ArrowButton(indexLayout, "L_ArrowT_00");
        upArrow = upArrowMemory;
    }
    mArrowT = (ArrowButton*)upArrow;
    ((ArrowButton*)upArrow)->setButtons(0x110000, 0);
    addWidget(mArrowT);
    ArrowButton* downArrow = new ArrowButton(indexLayout, "L_ArrowB_00");
    mArrowB = downArrow;
    (downArrow)->setButtons(0x220000, 1);
    addWidget(mArrowB);
    mInLayout = listLayout;
    mInAnim = 2;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = listLayout;
    mOutAnim = 3;
    mOutMode = 0;
    mIndexWindow.mInLayout = indexLayout;
    mIndexWindow.mInAnim = 3;
    mIndexWindow.mInMode = 0;
    ((LayoutAnim*)&mIndexWindow.mInMode)->showFirstFrame();
    mIndexWindow.mOutLayout = indexLayout;
    mIndexWindow.mOutAnim = 4;
    mIndexWindow.mOutMode = 0;
    TouchArea* cancelArea = new TouchArea();
    mTouchArea = cancelArea;
    field<s32>(cancelArea, 0x10) = 2;
    mTouchArea->mPriority = 2;
    addTouchArea(mTouchArea);
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &SRCRecordListWindow::enterWait, &SRCRecordListWindow::executeWait, NULL);
    mStateMachine.registerState(cState_Anim, "cState_Anim", &SRCRecordListWindow::enterAnim, &SRCRecordListWindow::executeAnim, NULL);
    addToDrawList(2);
    mIndexWindow.mPriority = 1;
    mIndexWindow.addToDrawList(2);
    sAreTextCommandsDynamic = false;
}
