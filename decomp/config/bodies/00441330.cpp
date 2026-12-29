MessageWindow::MessageWindow(const sead::SafeString& layoutName, const sead::SafeString& textPaneName, const sead::SafeString& arrowIconName)
    : LayoutWindow(1),
      mPositionKind(0),
      mChoiceNum(0),
      mChoice(-1),
      mLayoutName(layoutName),
      mArrowIcon(NULL),
      mPageWaitFrames(30),
      mWritesAtOnce(false),
      mClosesAtEnd(false)
{
    sAreTextCommandsDynamic = true;
    init(mLayoutName, NULL);

    AnimLayout* layout = mLayout;
    nw::lyt::Pane* pane = layout->findPane(textPaneName);
    GameTextBox* textBox = NULL;
    if (pane != NULL) {
        for (s32 typeInfo = pane->getRuntimeTypeInfo(); typeInfo != 0; typeInfo = *(s32*)typeInfo) {
            if (typeInfo == (s32)&sTextBoxTypeInfo) {
                textBox = (GameTextBox*)pane;
                break;
            }
        }
    }
    mText.setTextBox(textBox);

    if (arrowIconName.mStringTop[0] != '\0') {
        mArrowIcon = new ArrowIcon(layout, arrowIconName);
        mArrowIcon->setTouchButtons(3);
        addWidget(mArrowIcon);
    }

    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_cBaseState_Invalid, "cBaseState_Invalid", &MessageWindow::entercBaseState_Invalid, &MessageWindow::executecBaseState_Invalid, NULL);
    mStateMachine.registerState(cState_cBaseState_RunMsg, "cBaseState_RunMsg", &MessageWindow::entercBaseState_RunMsg, &MessageWindow::executecBaseState_RunMsg, &MessageWindow::exitcBaseState_RunMsg);
    mStateMachine.registerState(cState_cBaseState_WaitNext, "cBaseState_WaitNext", &MessageWindow::entercBaseState_WaitNext, &MessageWindow::executecBaseState_WaitNext, NULL);
    mStateMachine.registerState(cState_cBaseState_WaitChoice, "cBaseState_WaitChoice", &MessageWindow::entercBaseState_WaitChoice, &MessageWindow::executecBaseState_WaitChoice, NULL);
    mStateMachine.registerState(cState_cBaseState_EndMsg, "cBaseState_EndMsg", &MessageWindow::entercBaseState_EndMsg, &MessageWindow::executecBaseState_EndMsg, NULL);
    mStateMachine.registerState(cState_cBaseState_Reset, "cBaseState_Reset", &MessageWindow::entercBaseState_Reset, &MessageWindow::executecBaseState_Reset, NULL);
    mStateMachine.change(cState_cBaseState_Invalid);
    sAreTextCommandsDynamic = false;
}
