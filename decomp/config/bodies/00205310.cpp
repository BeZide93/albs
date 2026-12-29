EnemyBuzzBlob::EnemyBuzzBlob(ActorParam* param)
    : EnemyBase(param, &sEnemyBuzzBlobParam), mSpeed(0.01f), unk8C0(0.0f), mHitColorRate(0.0f), mTurnDirection(-1), mStep(0), mThunderHitAttr(NULL), mTargetAngle(0)
{
    mStateMachine.mOwner = NULL;

    sead::FixedSafeString<20> modelName;
    modelName.copy(mArgs[2] == 0 ? "BuzzBlob" : "BuzzBlob_Thunder");
    createModel(sEnemyBuzzBlobParam.mModelFlags, 0, mProfile->mModelResources[0]->findModelIndex(modelName), 0xB);

    createAnim(10);
    addAnim(0, "appear");
    addAnim(1, "wait");
    addAnim(2, "walk");
    addAnim(3, "walk_fast");
    addAnim(4, "biribiri_st");
    addAnim(5, "biribiri_ed");
    addAnim(6, "damage");
    addAnim(7, "dead");
    addAnim(8, "jitabata");
    addAnim(9, "piyopiyo");
    startAnim();
    if (mArgs[2] == 1) {
        createMaterialAnim(1);
        addMaterialAnim(0, "BuzzBlob_Thunder");
        startMaterialAnim();
        setMaterialAnimSpeed(1.0f);
        updateMaterialAnim(0);
        mThunderHitAttr = getHitAttr(1);
        changeHitAttr(mThunderHitAttr);
        mAttackShape->mFlags |= 0x20000;
        mAttackShape->mFlags |= 0x40000;
    }
    setAnimBlend(0);

    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyBuzzBlob::enterHide, &EnemyBuzzBlob::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyBuzzBlob::enterAppear, &EnemyBuzzBlob::executeAppear, &EnemyBuzzBlob::exitAppear);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyBuzzBlob::enterReaction, &EnemyBuzzBlob::executeReaction, &EnemyBuzzBlob::exitReaction);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyBuzzBlob::enterWait, &EnemyBuzzBlob::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyBuzzBlob::enterWalk, &EnemyBuzzBlob::executeWalk, NULL);
    mStateMachine.registerState(cState_BiriBiri, "cState_BiriBiri", &EnemyBuzzBlob::enterBiriBiri, &EnemyBuzzBlob::executeBiriBiri, NULL);
    mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyBuzzBlob::enterChase, &EnemyBuzzBlob::executeChase, NULL);
    mStateMachine.registerState(cState_Home, "cState_Home", &EnemyBuzzBlob::enterHome, &EnemyBuzzBlob::executeHome, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyBuzzBlob::enterDie, &EnemyBuzzBlob::executeDie, NULL);

    EventPlayerArg arg(Actor::getEventPlayerName()->cstr(), this);
    arg.mVariation = mArgs[2] == 0 ? 0 : 1;
    createEventPlayerFromArg(&arg, NULL);
    mEnemyFlags |= 0x8000;

    mStateMachine.change(param->mArgs[1] == 0 ? cState_Walk : cState_Hide);
    setExtraSphere(&sEnemyBuzzBlobExtraOffset, 0, 0.5f);
    setLaunchAnim(8, -1);
    mStunAnim = 9;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setFallAnim(8);
    setKnockBackAnim(6, -1, 0x7FFF);
    setDieKnockBack(7, -1, -1, 0.2f, 0.02f, 30, false, 0x7FFF);
    setAnimBlend(8);
    updateVisibility(mStateMachine.mState != cState_Hide);
    updateModel(NULL, 0);
}
