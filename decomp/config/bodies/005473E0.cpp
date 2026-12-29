bool FileFormatLayoutMgr::isMessageDone()
{
    return mWindow->MessageWindow::mStateMachine.mState == MessageWindow::cState_cBaseState_EndMsg;
}
