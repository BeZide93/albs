// The pane as a text box, or NULL if it is none.
static GameTextBox* toTextBox(nw::lyt::Pane* pane)
{
    if (pane != NULL) {
        for (s32 typeInfo = pane->getRuntimeTypeInfo(); typeInfo != 0; typeInfo = *(s32*)typeInfo) {
            if (typeInfo == (s32)&sTextBoxTypeInfo) return (GameTextBox*)pane;
        }
    }
    return NULL;
}

SRCRecordList::SRCRecordList(AnimLayout* countLayout, AnimLayout* listLayout, LayoutWindow* window)
    : mCountLayout(countLayout), mListLayout(listLayout), mMessageWriter(new MessageWriter(0x400, NULL, false)), mCountText(NULL),
      mCountMessage(new MessageInfo()), mTurnedPanel(NULL), mMedals(), mFirstMedal(-1), mTargetFirstMedal(-2), mScrollRate(1.0f)
{
    mListLayout->addTrack(0, "ScrollT", NULL);
    mListLayout->addTrack(1, "ScrollB", NULL);
    mCountLayout->addTrack(0, "CountRecord", NULL);
    mCountLayout->addTrack(1, "CountComplete", NULL);
    mCountLayout->addTrack(2, "LoopComplete", NULL);
    mCompleteAnim.mLayout = mCountLayout;
    mCompleteAnim.mIndex = 2;
    mCompleteAnim.mMode = 0;

    window->addWidget(this);
    for (s32 i = 0; i < 6; i++) {
        sead::FormatFixedSafeString<36> panelName("L_Panel_%02d", i);
        mPanels[safeIndex(i, 6)].initialize(mListLayout, panelName);
        window->addWidget(&mPanels[safeIndex(i, 6)]);
    }

    sead::SafeString fileName = mCountLayout->mLayout->mName;
    GameTextBox* textBox = toTextBox(mCountLayout->findPane("T_Medal_00"));
    mCountText = textBox;
    if (textBox != NULL && textBox->mTextId != NULL) sMessageMgr->getMessage(mCountMessage, fileName, textBox->mTextId);
}
