extern sead::SafeString sEnemyZoraMouthJointName;
extern MapMgr* sMapMgr;
extern sead::SafeString sEnemyZoraAnimNames[11];
extern EnemyParam sEnemyZoraParam;

static Rail* findRail(s32 index)
{
    sead::PtrArrayImpl* rails = sMapMgr->getRails();
    return (u32)index < (u32)rails->mPtrNum ? (Rail*)rails->mPtrs[index] : NULL;
}

EnemyZoraBase::EnemyZoraBase(ActorParam* param)
    : EnemyZoraType(param, &sEnemyZoraParam)
{
    mPointIndex = 0;
    mPointNum = 0;
    mTargetAngle = 0;
    mMouthJoint = 0;
    mShadowSize = 0.0f;
    mFirstWaitFrames = 1;
    mIsFirstWait = true;
    mEase = NULL;
    mHasTargetPoint = false;
    mTargetsPlayer = false;
    mTargetPoint = sead::Vector3f::zero;
    mStateMachine.mOwner = NULL;

    EaseOutAngle* ease = (EaseOutAngle*)operator new(sizeof(EaseOutAngle));
    if (ease != NULL) {
        ease->mStep = 0.029999997f;
        ease->mFrom = 0.0f;
        ease->mTo = 1.0f;
        ease->mProgress = 0.0f;
        ease->mValue = 0.0f;
        ease->mStartAngle = 0;
        ease->mEndAngle = 0;
    }
    mEase = ease;

    createAnim(11);
    for (s32 i = 0; i < 11; ++i) {
        addAnim(i, sEnemyZoraAnimNames[i]);
    }
    startAnim();
    playAnim(1, 0, 0);
    setAnimSpeed(0.0f);

    // It comes up at the points of a rail, a little above them.
    mRail = findRail(param->mRails[0]);
    mPointNum = 0;
    RailPoint** end = mRail->mPoints.ptrs() + mRail->mPoints.mPtrNum;
    for (RailPoint** point = mRail->mPoints.ptrs(); point != end; ++point) {
        sead::Vector3f& position = mPoints[safeIndex(mPointNum, 32)];
        position.x = (*point)->mPosition.x;
        position.y = (*point)->mPosition.y + 0.2f;
        position.z = (*point)->mPosition.z;
        ++mPointNum;
    }

    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    updateModel(NULL, 0);

    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 10;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_PreWait, "cState_PreWait", &EnemyZoraBase::enterPreWait, &EnemyZoraBase::executePreWait, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyZoraBase::enterWait, &EnemyZoraBase::executeWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyZoraBase::enterAppear, &EnemyZoraBase::executeAppear, NULL);
    mStateMachine.registerState(cState_Rotate, "cState_Rotate", &EnemyZoraBase::enterRotate, &EnemyZoraBase::executeRotate, NULL);
    mStateMachine.registerState(cState_ReRotate, "cState_ReRotate", &EnemyZoraBase::enterReRotate, &EnemyZoraBase::executeReRotate, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &EnemyZoraBase::enterAttack, &EnemyZoraBase::executeAttack, NULL);
    mStateMachine.registerState(cState_AttackWait, "cState_AttackWait", &EnemyZoraBase::enterAttackWait, &EnemyZoraBase::executeAttackWait, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &EnemyZoraBase::enterDisappear, &EnemyZoraBase::executeDisappear, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyZoraBase::enterReaction, &EnemyZoraBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyZoraBase::enterDie, &EnemyZoraBase::executeDie, NULL);
    mStateMachine.change(cState_PreWait);

    mEnemyFlags |= 0x8000;
    mMouthJoint = mModel->findJoint(sEnemyZoraMouthJointName);
    mPosition = mPoints[0];
    mPosition.y += -2.0f;
    mFirstWaitFrames = getRandom()->getU32(170) + 10;
    mEnemyFlags &= ~0x84;
    setMoveKind(3);
    mEnemyFlags |= 0x40000000;

    if (param->mRails[2] < 0 || param->mRails[3] < 0) {
        mHasTargetPoint = false;
    } else {
        mHasTargetPoint = true;
        Rail* rail = findRail(param->mRails[2]);
        RailPoint** targetEnd = rail->mPoints.ptrs() + rail->mPoints.mPtrNum;
        for (RailPoint** point = rail->mPoints.ptrs(); point != targetEnd; ++point) {
            mTargetPoint = (*point)->mPosition;
        }
    }

    mStunAnim = 10;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    (mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL)->mBoundRadius = 2.5f;
}
