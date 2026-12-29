// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

EnemyOctorok::EnemyOctorok(ActorParam* param)
    : EnemyBase(param, &sEnemyOctorokParam),
      mFreeRocks(NULL),
      mRockWork(NULL),
      mRockNumMax(0),
      mTargetAngle(0),
      mWalkTimer(0xFFFF),
      mMouthJoint(0),
      mShotCount(0),
      mWallCount(0),
      mRangeSq(0.0f),
      mHasHitWall(false),
      mTurnsLeft(false),
      mReturnsHome(false)
{
    mRocks.mStartEnd.mPrev = &mRocks.mStartEnd;
    mRocks.mStartEnd.mNext = &mRocks.mStartEnd;
    mRocks.mCount = 0;
    mFreeRocks = linkBlocks(unk8D4, 0xC, 4);
    mRockWork = unk8D4;
    mRockNumMax = 4;

    mOwnCollisionDelegate = EnemyOctorokDelegate(this, &EnemyOctorok::onCollide);
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;

    createAnim(9);
    for (s32 i = 0; i < 9; i++) addAnim(i, sEnemyOctorokAnimNames[i]);
    startAnim();
    updateModel(NULL, false);

    mStateMachine.initialize(this, 10);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 10;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyOctorok::enterWait, &EnemyOctorok::executeWait, NULL);
    mStateMachine.registerState(cState_Turn, "cState_Turn", &EnemyOctorok::enterTurn, &EnemyOctorok::executeTurn, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyOctorok::enterWalk, &EnemyOctorok::executeWalk, NULL);
    mStateMachine.registerState(cState_AttackNormal, "cState_AttackNormal", &EnemyOctorok::enterAttackNormal, &EnemyOctorok::executeAttackNormal, NULL);
    mStateMachine.registerState(cState_AttackEight, "cState_AttackEight", &EnemyOctorok::enterAttackEight, &EnemyOctorok::executeAttackEight, NULL);
    mStateMachine.registerState(cState_CreateRock, "cState_CreateRock", &EnemyOctorok::enterCreateRock, &EnemyOctorok::executeCreateRock, NULL);
    mStateMachine.registerState(cState_AttackTurn, "cState_AttackTurn", &EnemyOctorok::enterAttackTurn, &EnemyOctorok::executeAttackTurn, NULL);
    mStateMachine.registerState(cState_Stiff, "cState_Stiff", &EnemyOctorok::enterStiff, &EnemyOctorok::executeStiff, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyOctorok::enterReaction, &EnemyOctorok::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyOctorok::enterDie, &EnemyOctorok::executeDie, NULL);
    mStateMachine.change(cState_Wait);

    mEnemyFlags |= 0x8000;
    mMouthJoint = mModel->findJoint("mouth");
    setKnockBackAnim(4, -1, 0x7FFF);
    setDieKnockBack(7, 8, -1, 0.3f, 0.04f, 21, false, 0x7FFF);
    setLaunchAnim(5, -1);
    setFallAnim(5);
    mStunAnim = 6;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    for (s32 i = 0; i < mRockNumMax; i++) requestRock();

    switch (mArgs[2]) {
    case 0:
        mRangeSq = 15.0f * 15.0f;
        break;
    case 1:
        mRangeSq = 10.0f * 10.0f;
        break;
    default:
        mRangeSq = 7.0f * 7.0f;
        break;
    }
}
