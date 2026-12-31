ObjApple::ObjApple(ActorParam* param)
    : PickupItem(param),
      mDropPosition(sead::Vector3f::zero),
      mDropGoal(sead::Vector3f::zero),
      mGoalVelocity(sead::Vector3f::zero),
      mBounceNum(0)
{
    mShadow = createShadow(0);
    mModel = createModel(1, 0, 0, true, 0, 0);
    if (getActorId() == cActorId_ObjAppleGreen) {
        setItemNum(10);
    } else {
        setItemNum(9);
    }

    mStateMachine.initialize(this, 8);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjApple::enterFall, &ObjApple::executeFall, NULL);
    mStateMachine.registerState(cState_Fruit, "cState_Fruit", &ObjApple::enterFruit, &ObjApple::executeFruit, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjApple::enterStop, &ObjApple::executeStop, NULL);
    mStateMachine.registerState(cState_DropAroundTree, "cState_DropAroundTree", &ObjApple::enterDropAroundTree, &ObjApple::executeDropAroundTree, NULL);
    mStateMachine.registerState(cState_DropByArea, "cState_DropByArea", &ObjApple::enterDropByArea, &ObjApple::executeDropByArea, NULL);
    mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjApple::enterCarry, &ObjApple::executeCarry, NULL);
    mStateMachine.registerState(cState_WaterFloat, "cState_WaterFloat", &ObjApple::enterWaterFloat, &ObjApple::executeWaterFloat, NULL);
    mStateMachine.registerState(cState_Shrink, "cState_Shrink", &ObjApple::enterShrink, &ObjApple::executeShrink, NULL);

    if ((u16)mArgs[0] != 0) {
        mRotation = sIdentityQuat;
    } else {
        Actor* parent = sActorMgr->mTable.findById(mParentId);
        s32 branch = mArgs[2];
        if (parent != NULL && parent->getActorId() == cActorId_MassTreeApple) {
            const ActorModel* treeModel = ((MassTree*)parent)->getModel();
            if (treeModel != NULL) {
                sead::Matrix34f* branchMatrix = &treeModel->mSkeletonState->mMatrices[branch];
                mModel->mTiltBackRate = 0.0f;
                makeQuat(&mRotation, branchMatrix);
                mHangRate = 1.0f;
            }
        } else {
            mRotation = sIdentityQuat;
            mHangRate = 0.0f;
        }
    }
    mStateMachine.change(cState_Fruit);
    sead::Matrix34f rotation;
    makeRotation(&rotation, &mRotation);
    updateModel(&rotation, &mPosition);
}
