void FileSelectButtonBase::updateWait()
{
    if ((mTouchArea->mFlags & 8) != 0 && mTouchArea->mTouchFrames == 0 && mStateMachine.mState == cState_Stanby) playSE("SE_S_SELECT", NULL);
    if (mStateMachine.mState == cState_Decide && !mDecideAnim.isPlaying()) {
        mNextState = 0;
        return;
    }
    ButtonWidget::updateWait();
    if (!mIsDecided && mStateMachine.mState == cState_Decide) {
        mIsDecided = true;
        mTouchArea->mFlags &= ~0x40;
    }
    if (mIsKeyDecided && mStateMachine.mState == cState_Stanby && !mSelectAnim.isPlaying()) mStateMachine.change(cState_Decide);
}
