void RupeeBase::calc()
{
    sead::Vector3f vector;
    s32 b20[1];
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    LightTransition* transition = sLightMgr->mTransition;
    if (transition) {
        DarkLightFollower* darkLights = transition->mDarkLights;
        if (darkLights && darkLights->mEntryNum != 0) {
            mIsInDark = !isLit();
            u32* constantColor = mModel->getConstantColor(0, 5);
            field<s32>(b20, 0x0) = *constantColor;
            u8 alpha = field<u8>(b20, 0x3);
            if (!mIsInDark) {
                if (alpha == 0xFF) goto L4D;
                field<u8>(b20, 0x3) = alpha >= 0xEF ? 0xFF : alpha + 16;
            } else {
                if (alpha == 0) goto L4D;
                if (alpha > 16) {
                    field<u8>(b20, 0x3) = alpha - 16;
                } else {
                    field<u8>(b20, 0x3) = 0;
                }
            }
            mModel->setConstantColor(0, 5, (u32*)b20);
        }
    }
L4D:;
    mPosition.setAdd(mPosition, mVelocity);
    if ((u8)mStateMachine.mState != cState_Bound || mWaitTimer.mTime < mWaitTimer.mDuration) mPosition.setAdd(mPosition, mGroundVelocity);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateItem();
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    vector.x = mPosition.x;
    vector.y = y;
    vector.z = z;
    vector.y = y + mBoundHeight;
    updateModel(mAngle, &vector);
}
