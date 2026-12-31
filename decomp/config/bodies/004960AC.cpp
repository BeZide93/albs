void sead::GameFrameworkCtr::procFrame()
{
    enum { cDisplayState_Ready = 1, cDisplayState_Started = 2 };

    sGraphics->lockDrawContext();
    nngxRunCmdlist();
    procDraw();
    procCalc();
    procReset();
    swapDisplayBuffers();
    sGraphics->unlockDrawContext();

    sead::TickSpan frameTime;
    getTimeSince(&frameTime, &mFrameStartTick);
    mFrameTime = frameTime.mSpan;
    mFrameStartTick.mTick = nn::svc::getSystemTick();
    waitForVSync();

    u8& displayState = mDisplayState;
    if (displayState == cDisplayState_Ready) {
        nngxStartLcdDisplay();
        displayState = cDisplayState_Started;
    }
}
