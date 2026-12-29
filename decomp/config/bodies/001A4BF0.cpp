EnemyFunguin::EnemyFunguin(ActorParam* param)
    : EnemyBase(param, &sEnemyFunguinParam),
      mCollideDelegate(this, &EnemyFunguin::onCollide),
      mSpeed(0.0f),
      mReflectedAngle(0),
      mSlideAngle(0),
      mIsReflected(false),
      mIsBig(false),
      mHidesOnOtherLevel(false),
      mIsVariationSet(false)
{
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;

    createAnim(14);
    for (s32 i = 0; i < 14; i++) addAnim(i, sEnemyFunguinAnimNames[i]);
    startAnim();

    mStateMachine.initialize(this, 10);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 10;
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyFunguin::enterHide, &EnemyFunguin::executeHide, &EnemyFunguin::exitHide);
    mStateMachine.registerState(cState_Switch, "cState_Switch", &EnemyFunguin::enterSwitch, &EnemyFunguin::executeSwitch, &EnemyFunguin::exitSwitch);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyFunguin::enterWait, &EnemyFunguin::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyFunguin::enterWalk, &EnemyFunguin::executeWalk, NULL);
    mStateMachine.registerState(cState_Run, "cState_Run", &EnemyFunguin::enterRun, &EnemyFunguin::executeRun, NULL);
    mStateMachine.registerState(cState_SlipSt, "cState_SlipSt", &EnemyFunguin::enterSlipSt, &EnemyFunguin::executeSlipSt, NULL);
    mStateMachine.registerState(cState_SlipMd, "cState_SlipMd", &EnemyFunguin::enterSlipMd, &EnemyFunguin::executeSlipMd, NULL);
    mStateMachine.registerState(cState_SlipEd, "cState_SlipEd", &EnemyFunguin::enterSlipEd, &EnemyFunguin::executeSlipEd, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyFunguin::enterReaction, &EnemyFunguin::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyFunguin::enterDie, &EnemyFunguin::executeDie, NULL);

    if (mFlagNums[0] != 0) {
        if (param->mArgs[3] != 0) {
            mHidesOnOtherLevel = true;
            mStateMachine.change(cState_Hide);
        } else {
            mStateMachine.change(cState_Switch);
        }
    } else {
        switch (param->mArgs[1]) {
        case 1:
            mAngle = 0xC0000000;
            mStateMachine.change(cState_SlipSt);
            break;
        case 2:
            mAngle = 0x40000000;
            mStateMachine.change(cState_SlipSt);
            break;
        case 3:
            mAngle = 0x80000000;
            mStateMachine.change(cState_SlipSt);
            break;
        case 4:
            mAngle = 0;
            mStateMachine.change(cState_SlipSt);
            break;
        default:
            mStateMachine.change(cState_Wait);
            break;
        }
    }

    setExtraSphere(&sEnemyFunguinExtraOffset, 0, 0.6f);
    if (param->mArgs[2] == 1) {
        mModelScale.x = mModelScale.y = mModelScale.z = 1.9f;
        mAttackSize.x = mAttackSize.y = mAttackSize.z = 1.9f;
        mBodySize.x = mBodySize.y = mBodySize.z = 1.9f;
        setExtraSphere(&sEnemyFunguinExtraOffset, 0, 1.0f);
        setLife((s32)(getLifeMax() * 7.5));
        mIsBig = true;
    }
    updateModel(NULL, 0);
    mEnemyFlags |= 0x8000;
    setKnockBackAnim(mIsBig ? 4 : 3, -1, 0x7FFF);
    setDieKnockBack(1, 2, -1, mIsBig ? 0.2f : 0.28f, 0.03f, 20, false, 0x7FFF);
    setLaunchAnim(12, -1);
    setFallAnim(12);
    mStunAnim = 13;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
}
