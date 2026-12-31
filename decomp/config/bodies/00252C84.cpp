static Rail* railOf(s32 index)
{
    const sead::PtrArrayImpl* rails = sMapMgr->getRails();
    return (u32)rails->mPtrNum > (u32)index ? (Rail*)rails->mPtrs[index] : NULL;
}

ObjTurtleTurn::ObjTurtleTurn(ActorParam* param)
    : CarryObject(param, true),
      mTurtleModel(NULL),
      mAnimator(NULL),
      mShadow(createShadow(0)),
      unk524(0),
      mContactNormal(sead::Vector3f::zero),
      mGroundMove(sead::Vector3f::zero),
      mThrowTarget(sead::Vector3f::zero),
      mBaseY(param->mPosition.y),
      mModelScale(1.0f),
      mShape(NULL),
      mMoveDelegate(this, &ObjTurtleTurn::onMoveContact),
      unk568(0),
      mAngleX(0),
      mMother(NULL),
      mRidePosition(sead::Vector3f::zero),
      mRideAngle(0),
      mMessageEvent("\203\126\203\130\203\145\203\200\203\201\203\142\203\132\201\133\203\127\203\103\203\170\203\223\203\147" /* システムメッセージイベント */, 0, 0, true),
      mWaterPosition(mPosition),
      mIsFlowEventDone(false),
      mFlowDelegate(NULL, NULL),
      mStartDelegate(this, &ObjTurtleTurn::onFlowStart),
      mIsMessageRequested(false)
{
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;

    mTurtleModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = createAnimator(6, true);
    for (s32 i = 0; i < 6; i++) {
        mAnimator->loadResource_00169688(i, sObjTurtleTurnAnimNames[i], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->update();
    mModel = mTurtleModel;
    mShadow->setVisible(true);

    createInteractShape(0);
    mShape = (CollisionShapeSphere*)mInteractShape;
    mShape->mAttribute = 0xE4;
    mBody.mShape = mShape;
    s32 ownerId = mId;
    mBody.setOwner(&ownerId);
    mBody.mRoom = mRoom;
    sCollisionMgr->addBody(&mBody, 0);
    registerInteractCollider();

    mStateMachine.initialize(this, 9);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjTurtleTurn::enterWait, &ObjTurtleTurn::executeWait, NULL);
    mStateMachine.registerState(cState_Lifted, "cState_Lifted", &ObjTurtleTurn::enterLifted, &ObjTurtleTurn::executeLifted, NULL);
    mStateMachine.registerState(cState_Thrown, "cState_Thrown", &ObjTurtleTurn::enterThrown, &ObjTurtleTurn::executeThrown, NULL);
    mStateMachine.registerState(cState_ParentChase, "cState_ParentChase", &ObjTurtleTurn::enterParentChase, &ObjTurtleTurn::executeParentChase, NULL);
    mStateMachine.registerState(cState_FallWater, "cState_FallWater", &ObjTurtleTurn::enterFallWater, &ObjTurtleTurn::executeFallWater, NULL);
    mStateMachine.registerState(cState_StartEvent, "cState_StartEvent", &ObjTurtleTurn::enterStartEvent, &ObjTurtleTurn::executeStartEvent, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &ObjTurtleTurn::enterHide, &ObjTurtleTurn::executeHide, NULL);
    mStateMachine.registerState(cState_GoUpWater, "cState_GoUpWater", &ObjTurtleTurn::enterGoUpWater, &ObjTurtleTurn::executeGoUpWater, NULL);
    mStateMachine.registerState(cState_GoDownWater, "cState_GoDownWater", &ObjTurtleTurn::enterGoDownWater, &ObjTurtleTurn::executeGoDownWater, NULL);

    mAngleX = param->mAngleX;
    mStateMachine.change(cState_Wait);
    if (param->mRails[0] >= 0 && param->mRails[1] >= 0) {
        const Rail* rail = railOf(param->mRails[0]);
        for (s32 i = 0; i < rail->mPoints.mPtrNum; i++) {
            mThrowTarget = rail->mPoints.unsafeAt(i)->mPosition;
        }
    }
    if (mFlagNums[0] != 0 && isFlagOn(0)) mStateMachine.change(cState_ParentChase);

    mFlowDelegate = ObjTurtleTurnFlowDelegate(this, &ObjTurtleTurn::onFlowEvent);
    mMessageEvent.mFlowPlayer.mEventHandler = &mFlowDelegate;
    mMessageEvent.mStartCallback = (EventCallback*)&mStartDelegate;
    mViewDistanceSq = -1.0f;
    updateModel();
    mFlags |= 2;
    registerEventReceiver();
}
