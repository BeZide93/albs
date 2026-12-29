AreaWarpHole::AreaWarpHole(ActorParam* param)
    : WarpHoleBase(param),
      mChangeDelegate(NULL),
      mShape(createShape(0)),
      mShapeRadius(getShapeHalfSize(0, 1)),
      mCameraEvent(new CameraEvent("\203\217\201\133\203\166\203\136\203\117\203\103\203\170\203\223\203\147" /* ワープタグイベント */, mId, 0, true)),
      mIsEventRequested(false),
      mIsWarpRequested(false),
      mIsWarping(false),
      mIsEventEnded(false),
      mCameraRequest(0),
      mCameraFrames(0)
{
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mLandEffect.mEvent = NULL;
    mCameraEvent->mPriority = 4;
    mOwnContactDelegate.mOwner = this;
    (bool (AreaWarpHole::*&)())mOwnContactDelegate.mFunction = &AreaWarpHole::onContact;

    mStateMachine.initialize(this, 5);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.registerState(cState_Hide, "cState_Hide", &AreaWarpHole::enterHide, &AreaWarpHole::executeHide, NULL);
    mStateMachine.registerState(cState_Show, "cState_Show", &AreaWarpHole::enterShow, &AreaWarpHole::executeShow, NULL);
    mStateMachine.registerState(cState_Hold, "cState_Hold", &AreaWarpHole::enterHold, &AreaWarpHole::executeHold, NULL);
    mStateMachine.registerState(cState_Near, "cState_Near", &AreaWarpHole::enterNear, &AreaWarpHole::executeNear, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &AreaWarpHole::enterWait, &AreaWarpHole::executeWait, NULL);
    if (!isFlagOn(0)) {
        mStateMachine.change(cState_Hide);
    } else {
        EventPlayerHost::createEventPlayer(this);
        mStateMachine.change(cState_Near);
    }

    mShape->update();
    registerEventReceiver();
    startArrivalCamera();
}
