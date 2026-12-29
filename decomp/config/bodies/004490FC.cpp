enum { cTouchFlag_Enabled = 0x40 };

void FieldMap::enterAreaAnim()
{
    mZoomAnim.mMode = 0;
    mZoomAnim.play(1.0f);
    mTouchArea->reset();
    mTouchArea->mPane = NULL;
    mTouchArea->mFlags &= ~cTouchFlag_Enabled;

    for (s32 i = 0; i < 20; i++) {
        PinSticked* pin = ((sead::PtrArray<PinSticked>&)mStuckPins).at(i);
        if (pin->mStateMachine.mState != PinSticked::cState_Invalid) pin->mStateMachine.change(PinSticked::cState_SwitchToL);
    }

    mScopeButton->setTouchable(false);
    mKinStaButton->setTouchable(false, false);
    mMapSwitch->mStateMachine.changeTo(MapSwitchButton::cState_Invalid);
    if (mPinStockNum != 0) mPinBaseTouchArea->mFlags &= ~cTouchFlag_Enabled;
    if (!mScopeButton->mIsOn) {
        mScopeButton->turnOn(true);
        mScopeButton->mExtendAnim.play(1.0f);
    }

    if (!mIsZoomedByStage) {
        if (mScopeButton->mIsToggled) playSE("SE_S_MAP_ZOOM_IN_DECIDE", NULL);
        playSE("SE_S_MAP_ZOOM_IN", NULL);
    }
}
