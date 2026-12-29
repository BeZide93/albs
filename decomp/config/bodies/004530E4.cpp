// The pane as a text box of the game, or NULL if it is none.
static GameTextBox* toGameTextBox(nw::lyt::Pane* pane)
{
    if (pane != NULL) {
        for (s32 typeInfo = pane->getRuntimeTypeInfo(); typeInfo != 0; typeInfo = *(s32*)typeInfo) {
            if (typeInfo == (s32)&sGameTextBoxTypeInfo) return (GameTextBox*)pane;
        }
    }
    return NULL;
}

SelectWarpPoint::SelectWarpPoint()
    : LayoutWindow(0),
      mLeftNameText(NULL),
      mRightNameText(NULL),
      mPointName(L""),
      mPrevPointName(L""),
      mAreaPane(NULL),
      mNextPointName(L""),
      mLeftArrow(NULL),
      mRightArrow(NULL),
      mIsClosingArrows(false)
{
    sAreTextCommandsDynamic = true;
    init(sSelectWarpPointName, NULL);

    AnimLayout* layout = mLayout;
    layout->createTracks(7);
    layout->addTrack(0, "Out", NULL);
    layout->addTrack(1, "In", NULL);
    layout->addTrack(2, "ScrollR", NULL);
    layout->addTrack(3, "ScrollL", NULL);
    layout->addTrack(4, "TouchOut", NULL);
    layout->addTrack(5, "TouchIn", NULL);
    layout->addTrack(6, "Decide", NULL);
    mInLayout = layout;
    mInAnim = 1;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 0;
    mDecideAnim.mLayout = layout;
    mDecideAnim.mIndex = 6;
    mDecideAnim.mMode = 0;

    mLeftNameText = toGameTextBox(layout->findPane("T_WarpPointNameL_00"));
    mRightNameText = toGameTextBox(layout->findPane("T_WarpPointNameR_00"));
    mAreaPane = layout->findPane("N_Area_00");
    mLeftArrow = new SelectWarpPointArrow(layout, "L_ArrowL_00", 0x660000);
    mRightArrow = new SelectWarpPointArrow(layout, "L_ArrowR_00", 0x990000);

    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &SelectWarpPoint::enterWait, &SelectWarpPoint::executeWait, NULL);
    mStateMachine.registerState(cState_ScrollRight, "cState_ScrollRight", &SelectWarpPoint::enterScrollRight, &SelectWarpPoint::executeScrollRight, NULL);
    mStateMachine.registerState(cState_ScrollLeft, "cState_ScrollLeft", &SelectWarpPoint::enterScrollLeft, &SelectWarpPoint::executeScrollLeft, NULL);
    mStateMachine.registerState(cState_TouchOut, "cState_TouchOut", &SelectWarpPoint::enterTouchOut, &SelectWarpPoint::executeTouchOut, NULL);
    mStateMachine.registerState(cState_TouchIn, "cState_TouchIn", &SelectWarpPoint::enterTouchIn, &SelectWarpPoint::executeTouchIn, NULL);
    mStateMachine.registerState(cState_Decide, "cState_Decide", &SelectWarpPoint::enterDecide, &SelectWarpPoint::executeDecide, NULL);
    mPriority = 80;
    sAreTextCommandsDynamic = false;
}
