TalkWindow::TalkWindow(s32 kind)
    : MessageWindow((u32)kind < 10 ? sTalkWindowLayoutNames[kind] : sTalkWindowLayoutNames[0], "T_3lines_00", "L_ArrowIcon_00"),
      mButtonAnim(NULL),
      mNamePane(NULL),
      mNamePaneWidth(0.0f)
{
    AnimLayout* layout = mLayout;
    if (kind == 9) {
        layout->createTracks(9);
    } else if (kind == 4) {
        layout->createTracks(8);
    } else {
        layout->createTracks(7);
    }
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Action", NULL);
    layout->addTrack(3, "InOutBtn2", NULL);
    layout->addTrack(4, "InOutBtn3", NULL);
    layout->addTrack(5, "InOutBtn4", NULL);
    layout->addTrack(6, "Loop", NULL);
    if (kind == 9) {
        layout->addTrack(7, "InSaveIcon", NULL);
        layout->addTrack(8, "LoopSaveIcon", NULL);
    } else if (kind == 4) {
        layout->addTrack(7, "Color", NULL);
    }

    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mButtonAnim2.mLayout = layout;
    mButtonAnim2.mIndex = 3;
    mButtonAnim2.mMode = 0;
    mButtonAnim3.mLayout = layout;
    mButtonAnim3.mIndex = 4;
    mButtonAnim3.mMode = 0;
    mButtonAnim4.mLayout = layout;
    mButtonAnim4.mIndex = 5;
    mButtonAnim4.mMode = 0;

    mTouchArea = new TouchArea();
    mTouchArea->connect(this, layout);
    mTouchArea->mButtons = 0x1B;
    mTouchArea->mFlags |= 1;

    sead::FixedSafeString<16> name;
    for (s32 i = 0; i < 4; i++) {
        name.format("L_Btn_%02d", i);
        mButtons[i] = new TalkButton(mLayout, name.cstr());
        addWidget(mButtons[i]);
        mButtons[i]->mNextState = 1;
    }
    mPageWaitFrames = 0;

    if (kind != 9) {
        mNamePane = mLayout->findPane("W_Name_00");
        if (mNamePane != NULL) mNamePaneWidth = mNamePane->mSize.x;
    }
    mText.setPlaysSound(mNamePane != NULL);

    mTalkStateMachine.initialize(this, 6);
    mTalkStateMachine.registerState(cState_Invalid, "cState_Invalid", &TalkWindow::enterInvalid, &TalkWindow::executeInvalid, NULL);
    mTalkStateMachine.registerState(cState_WriteMsg, "cState_WriteMsg", &TalkWindow::enterWriteMsg, &TalkWindow::executeWriteMsg, NULL);
    mTalkStateMachine.registerState(cState_BtnIn, "cState_BtnIn", &TalkWindow::enterBtnIn, &TalkWindow::executeBtnIn, NULL);
    mTalkStateMachine.registerState(cState_BtnWait, "cState_BtnWait", &TalkWindow::enterBtnWait, &TalkWindow::executeBtnWait, NULL);
    mTalkStateMachine.registerState(cState_Branch, "cState_Branch", &TalkWindow::enterBranch, &TalkWindow::executeBranch, NULL);
    mTalkStateMachine.registerState(cState_BtnOut, "cState_BtnOut", &TalkWindow::enterBtnOut, &TalkWindow::executeBtnOut, NULL);

    nw::lyt::Pane* windowPane = mLayout->findPane("N_Window_00");
    if (windowPane != NULL) {
        windowPane->mTranslate.y = 0.0f;
        windowPane->mFlags |= 0x10;
    }
    TalkWindow::setPositionKind(mPositionKind);
}
