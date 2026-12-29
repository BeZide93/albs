static inline void startTimer(Timer* timer, u32 frames)
{
    timer->mDuration = frames;
    timer->mRate = frames == 0 ? 0.0f : 1.0f / frames;
    timer->mTime = 0;
}

ObjMagicBottle::ObjMagicBottle(ActorParam* param)
    : PickupItem(param),
      mBottleModel(NULL),
      mBottleShadow(createShadow(0)),
      mHalfSizeY(getShapeHalfSize(0, 1)),
      unk510(0.0f),
      mPrevBoundHeight(0.0f),
      mIsDropped(false),
      mBoundHeight(0.0f),
      mGetDemoDelegate(this, &ObjMagicBottle::onGetDemoStart),
      mIsBoundSoundReady(false),
      mNeedsGetDemo(false)
{
    startTimer(&mBoundTimer, 0xFFFF);
    mFallTimer.mTime = 0;
    mFallTimer.mDuration = 0;
    mFallTimer.mRate = 1.0f;
    mShadow = mBottleShadow;

    mBottleModel = createModel(1, 0, 0, true, 0, 0);
    mModel = mBottleModel;
    mModel->mFlags |= 0x40000000;
    makeMatrixY(&mModel->mMatrix, mAngle, &mPosition);
    mBottleModel->updateMatrix();

    mStateMachine.initialize(this, 8);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.registerState(cState_Bound, "cState_Bound", &ObjMagicBottle::enterBound, &ObjMagicBottle::executeBound, NULL);
    mStateMachine.registerState(cState_Blow, "cState_Blow", &ObjMagicBottle::enterBlow, &ObjMagicBottle::executeBlow, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjMagicBottle::enterFall, &ObjMagicBottle::executeFall, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjMagicBottle::enterStop, &ObjMagicBottle::executeStop, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjMagicBottle::enterCarry, &ObjMagicBottle::executeCarry, NULL);
    mStateMachine.registerState(cState_WaterFloat, "cState_WaterFloat", &ObjMagicBottle::enterWaterFloat, &ObjMagicBottle::executeWaterFloat, NULL);
    mStateMachine.registerState(cState_Shrink, "cState_Shrink", &ObjMagicBottle::enterShrink, &ObjMagicBottle::executeShrink, NULL);
    mStateMachine.registerState(cState_GetDemo, "cState_GetDemo", &ObjMagicBottle::enterGetDemo, &ObjMagicBottle::executeGetDemo, NULL);

    mIsDropped = mSerial >= 0 ? 0 : param->mArgs[0];
    if (mSerial < 0 && param->mArgs[0] != 0) {
        mStateMachine.change(cState_Blow);
    } else {
        mStateMachine.change(cState_Stop);
    }
    if (!sEventMgr->isFlagOn(0x3C5)) registerEventReceiver();
}
