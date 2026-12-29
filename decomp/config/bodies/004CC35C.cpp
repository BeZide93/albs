static EnemyShadowLink* findShadowLink()
{
    ActorBase** end = sActorMgr->mTable.mEnd;
    for (ActorBase** actor = sActorMgr->mTable.mActors; actor != end; actor++) {
        EnemyShadowLink* shadowLink = sead::DynamicCast<EnemyShadowLink>(*actor);
        if (shadowLink && shadowLink->getActorId() == cActorId_EnemyShadowLink) return shadowLink;
    }
    return NULL;
}

EnemyBee::EnemyBee(ActorParam* param)
    : EnemyBase(param, &sEnemyBeeParam),
      mStartHeight(param->mPosition.y + 3.0f),
      mIsGolden(false),
      mKind(cEnemyBeeKind_Drop),
      unk8F4(0),
      mOwnCollisionDelegate(this, &EnemyBee::onCollision),
      mNeedsTwinkle(false),
      mIsAttackDelayOver(false),
      mIsCaught(false),
      mTargetEnemyId(0),
      mFirePillarId(0),
      mWanderTargetId(0),
      mStateBeforeFirePillar(0),
      unk938(0),
      mHoverTimer(70, 1.0f),
      mStep(0),
      mCircleTimer(130, 1.0f),
      mCircleAngle(0),
      mWanderCounter(0xFFFF),
      mHasShadowLinkBadge(false),
      mIsWanderTargetInHeight(false),
      mHitCooldown(10),
      mAge(0),
      mCurrentHitAttr(NULL),
      mAttackDelegate(NULL, NULL),
      mOwnHitFilterDelegate(NULL, NULL),
      mMoveTimer(0xFFFF)
{
    mStateMachine.mOwner = NULL;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    mHoverOffset.x = 0.0f;
    mHoverOffset.y = 0.0f;
    mHoverOffset.z = 0.0f;
    Course course = sStageMgr->mLocation.mCourse;
    mIsCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle;
    mHasPlayerBadge = sPlayerMgr->getItemLevel(0x21) != 0;
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    mPosition.y = mStartHeight;

    createAnim(2);
    for (s32 i = 0; i < 2; i++) addAnim(i, sEnemyBeeAnimNames[i]);
    startAnim();
    setAnimFrame(getRandom()->getU32(60));
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyBeeMaterialAnimNames[0]);
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    updateModel(NULL, 0);
    mMinHeightDiff = -1.0f;
    mMaxHeightDiff = 2.4f;

    u8 isGolden = param->mArgs[1];
    (u8&)mIsGolden = isGolden;
    if (isGolden == 0) {
        setMaterialAnimFrame(0.0f);
    } else if (isGolden == 1) {
        setMaterialAnimFrame(1.0f);
        mNeedsTwinkle = true;
    }
    if (mIsCrossBattle) {
        EnemyShadowLink* shadowLink = findShadowLink();
        if (shadowLink && shadowLink->mEntry->mHasBadgeBee) mHasShadowLinkBadge = true;
    }

    mCurrentHitAttr = mDefaultHitAttr;
    mEnemyFlags &= ~0x20;
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~0x80;
    disableAttack();

    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 14;
    mStateMachine.initialize(this, 14);
    mStateMachine.registerState(cState_Tree, "cState_Tree", &EnemyBee::enterTree, &EnemyBee::executeTree, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyBee::enterReaction, &EnemyBee::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyBee::enterDie, &EnemyBee::executeDie, NULL);
    mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyBee::enterChase, &EnemyBee::executeChase, NULL);
    mStateMachine.registerState(cState_Swarm, "cState_Swarm", &EnemyBee::enterSwarm, &EnemyBee::executeSwarm, NULL);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &EnemyBee::enterEscape, &EnemyBee::executeEscape, NULL);
    mStateMachine.registerState(cState_AttackPlayer, "cState_AttackPlayer", &EnemyBee::enterAttackPlayer, &EnemyBee::executeAttackPlayer, NULL);
    mStateMachine.registerState(cState_AttackEnemy, "cState_AttackEnemy", &EnemyBee::enterAttackEnemy, &EnemyBee::executeAttackEnemy, NULL);
    mStateMachine.registerState(cState_ChargeFirePillar, "cState_ChargeFirePillar", &EnemyBee::enterChargeFirePillar, &EnemyBee::executeChargeFirePillar, NULL);
    mStateMachine.registerState(cState_TurnFirePillar, "cState_TurnFirePillar", &EnemyBee::enterTurnFirePillar, &EnemyBee::executeTurnFirePillar, NULL);
    mStateMachine.registerState(cState_Wander, "cState_Wander", &EnemyBee::enterWander, &EnemyBee::executeWander, NULL);
    mStateMachine.registerState(cState_AttackPlayerBattle, "cState_AttackPlayerBattle", &EnemyBee::enterAttackPlayerBattle, &EnemyBee::executeAttackPlayerBattle, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &EnemyBee::enterErase, &EnemyBee::executeErase, NULL);
    mStateMachine.registerState(cState_ChaseGoldBee, "cState_ChaseGoldBee", &EnemyBee::enterChaseGoldBee, &EnemyBee::executeChaseGoldBee, NULL);

    if (!sEventMgr->isFlagOn(0x6B) && param->mArgs[2] == 0 && !mIsCrossBattle) {
        mStateMachine.change(cState_Erase);
    } else {
        startFirstState((EnemyBeeKind)param->mArgs[2]);
    }
    mEnemyFlags |= 0x8000;
    if (mStateMachine.mState == cState_Tree || mStateMachine.mState == cState_Escape) {
        mEnemyFlags &= ~0x10;
    } else {
        mEnemyFlags |= 0x10;
    }
    disableCodes5And6();
    mIgnoresSameKind = true;
    mHitCounter.start(9);
    mBodyOffset.y = -1.5f;
    mAttackOffset.y = -1.5f;
    registerEventReceiver();
    mAttackDelegate = EnemyBeeDelegate(this, &EnemyBee::onAttackContact);
    setAttackDelegate((ContactDelegate*)&mAttackDelegate);
    mOwnHitFilterDelegate = EnemyBeeDelegate(this, &EnemyBee::filterOwnHit);
    mHitFilter = (EnemyBaseDelegate*)&mOwnHitFilterDelegate;
    setMoveKind(2);
    mEnemyFlags |= 0x20000000;
    mBodyShape->mFlags |= 0x200000;
}
