SRCSignBoard::SRCSignBoard()
    : LayoutWindow(1)
{
    s32 b40[5];
    mStateMachine.mOwner = NULL;
    mPanel = new ShadowLinkPanel(sSRCSignBoardTLayoutName);
    mArrowIcon = NULL;
    mGuidePane = NULL;
    mPosAnim.mMode = 0;
    mPosAnim.mIndex = -1;
    mPosAnim.mFrame = 0.0f;
    mPosAnim.mLayout = NULL;
    mWindowAnim.mMode = 0;
    mWindowAnim.mIndex = -1;
    mWindowAnim.mFrame = 0.0f;
    mWindowAnim.mLayout = NULL;
    mGuideAnim.mMode = 0;
    mGuideAnim.mIndex = -1;
    mGuideAnim.mFrame = 0.0f;
    mGuideAnim.mLayout = NULL;
    mRankAnimNum = 0;
    mRankAnims = NULL;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_ArrowIn, "cState_ArrowIn", &SRCSignBoard::enterArrowIn, &SRCSignBoard::executeArrowIn, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &SRCSignBoard::enterWait, &SRCSignBoard::executeWait, NULL);
    mStateMachine.registerState(cState_LeaveDecide, "cState_LeaveDecide", &SRCSignBoard::enterLeaveDecide, &SRCSignBoard::executeLeaveDecide, NULL);
    mStateMachine.registerState(cState_GuideRemove, "cState_GuideRemove", &SRCSignBoard::enterGuideRemove, &SRCSignBoard::executeGuideRemove, NULL);
    mStateMachine.registerState(cState_AskLeave, "cState_AskLeave", &SRCSignBoard::enterAskLeave, &SRCSignBoard::executeAskLeave, NULL);
    sAreTextCommandsDynamic = true;
    SRCSignBoardTextSearcher textSearcher;
    init(sSRCSignBoardTLayoutName, &textSearcher);
    AnimLayout* layout = mLayout;
    sAreTextCommandsDynamic = false;
    layout->createTracks(0xC);
    for (s32 i = 0; i < 8; i++) {
        layout->addTrack(i, sSRCSignBoardTAnimNames[i], NULL);
    }
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mGuideAnim.mLayout = layout;
    mGuideAnim.mIndex = 7;
    mGuideAnim.mMode = 0;
    mGuideAnim.showFirstFrame();
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    addTouchArea(touchArea_);
    mTouchArea->mButtons = 16;
    void* p3 = operator new(0x44);
    void* p4 = p3;
    if (p4) {
        new (p4) ArrowIcon(layout, "L_Arrow_00");
        p3 = p4;
    }
    mArrowIcon = (ArrowIcon*)p3;
    addWidget((Widget*)p3);
    mArrowIcon->mTouchArea->mButtons = 0x8003;
    new (b40) sead::SafeString("T_MedalNum_00");
    mPanel->setTextBoxes(layout, "T_PlayerName_00", "T_MedalNum_00");
    mPanel->setUserNameTextBox(layout, "T_UserName_00");
    mPanel->setRoomTextBox(layout, sSRCSignBoardTMessagePaneName);
    mPanel->createRewardCounter(layout, "L_RupeeNum_00", this);
    void* p5 = operator new[](0x30, NULL, 4);
    if (p5) {
        __aeabi_vec_ctor_nocookie_nodtor(p5, (void*)&func_00231994, 0xC, 4);
        if (p5) {
            mRankAnims = (LayoutAnim*)p5;
            mRankAnimNum = 4;
        }
    }
    s32 level = 0;
    do {
        layout->addTrack(level + 8, sSRCSignBoardTLevelAnimNames[level], NULL);
        LayoutAnim* rankAnim = (u32)mRankAnimNum > (u32)level ? &mRankAnims[level] : mRankAnims;
        s32 v30 = (s32)b40 + (safeIndex(level, 4) << 2);
        rankAnim->mMode = 0;
        rankAnim->mLayout = layout;
        rankAnim->mIndex = level + 8;
        s32 rankAnimNum = mRankAnimNum;
        s32* p7 = &mRankAnimNum;
        s32 v31 = rankAnimNum;
        s32 v32 = level;
        if ((u32)v31 > (u32)v32) {
            rankAnimNum = p7[1];
            p7 = (s32*)(level * 3);
        }
        level++;
        field<s32>(v30, 0x0) = (u32)v31 > (u32)v32 ? rankAnimNum + ((s32)p7 << 2) : p7[1];
    } while (level < 4);
    mPanel->setRankAnims((LayoutAnim*)field<s32>(b40, 0x0), (LayoutAnim*)field<s32>(b40, 0x4), (LayoutAnim*)field<s32>(b40, 0x8), (LayoutAnim*)field<s32>(b40, 0xC));
    mGuidePane = layout->findPane("N_Guide_00");
    addToDrawList(2);
}
