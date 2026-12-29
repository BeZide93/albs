EnemyReaction::EnemyReaction(EnemyBase* enemy)
    : mStep(0),
      mTimer(0xFFFF),
      mEnemy(enemy),
      mFlags(0),
      unk3A(0),
      mVelocity(sead::Vector3f::zero),
      mScale(sead::Vector3f::ones),
      mFlatAngle(0),
      mFlatScale(sead::Vector3f::ones),
      mIsFlat(false),
      mAngleOffset(0),
      mAngleSpeed(0),
      mOffset(sead::Vector3f::zero),
      mSavedPushRate(1.0f),
      mSavedCollisionMask(0),
      mStartAngle(0),
      mStartPlayerPosition(sead::Vector3f::zero),
      mSavedScale(1.0f),
      mTurnAngle(0),
      mTurnFrames(4),
      mKnockBackAnimBlend(2),
      mKnockBackAnim(-1),
      mTurnMask(0),
      mFaintKnockBackRate(1.0f),
      mLaunchPitch(0),
      mLaunchHeight(0.0f),
      unk17C(0.0f),
      mLaunchAnim(-1),
      mLaunchRotation(-1),
      mHammerShockGravity(0.0f),
      mTornadoFrames(0),
      mTornadoFrame(0),
      mIsTornadoStun(false),
      mTornadoGravity(0.0f),
      mFallPitch(0),
      mFallStartHeight(0.0f),
      mFallGroundHeight(0.0f),
      mFallKind(0),
      mFallFrames(0),
      mFallAnim(-1),
      mFallCheckHeight(0.0f),
      mIsFallChecked(false),
      mShakeAngle(0),
      mShakeRate(1.0f),
      mSandPillarPosition(sead::Vector3f::zero),
      mSandPillarAnim(-1),
      mSandPillarEndAnim(-1),
      mIsSandPillarEnd(false),
      mStunSwingRate(1.0f),
      mStunSwingAngle(0),
      mStunSwingSize(0),
      mFreezeFrames(180),
      mComebackFrames(60),
      mStunEffect(NULL),
      mStunEffectId(0),
      mFireEffect(NULL),
      mFireEffectId(0),
      mDeathEffect(NULL),
      mDeathEffectId(0)
{
    typedef StateMachine<EnemyReaction>::Exit Exit;

    mStateMachine.initialize(this, 33);
    mStateMachine.registerState(cRT_None, "cRT_None", &EnemyReaction::enterNone, &EnemyReaction::executeNone, (Exit)&EnemyReaction::exitNone);
    mStateMachine.registerState(cRT_SandPillarLiftUp, "cRT_SandPillarLiftUp", &EnemyReaction::enterSandPillarLiftUp, &EnemyReaction::executeSandPillarLiftUp, (Exit)&EnemyReaction::exitSandPillarLiftUp);
    mStateMachine.registerState(cRT_AttackBack, "cRT_AttackBack", &EnemyReaction::enterAttackBack, &EnemyReaction::executeAttackBack, (Exit)&EnemyReaction::exitAttackBack);
    mStateMachine.registerState(cRT_Boyoyon, "cRT_Boyoyon", &EnemyReaction::enterBoyoyon, &EnemyReaction::executeBoyoyon, (Exit)&EnemyReaction::exitBoyoyon);
    mStateMachine.registerState(cRT_IceFreeze, "cRT_IceFreeze", &EnemyReaction::enterIceFreeze, &EnemyReaction::executeIceFreeze, (Exit)&EnemyReaction::exitIceFreeze);
    mStateMachine.registerState(cRT_HammerShockFreeze, "cRT_HammerShockFreeze", &EnemyReaction::enterHammerShockFreeze, &EnemyReaction::executeHammerShockFreeze, (Exit)&EnemyReaction::exitHammerShockFreeze);
    mStateMachine.registerState(cRT_TornadoFreeze, "cRT_TornadoFreeze", &EnemyReaction::enterTornadoFreeze, &EnemyReaction::executeTornadoFreeze, (Exit)&EnemyReaction::exitTornadoFreeze);
    mStateMachine.registerState(cRT_BoomerangHookshotFreeze, "cRT_BoomerangHookshotFreeze", &EnemyReaction::enterBoomerangHookshotFreeze, &EnemyReaction::executeBoomerangHookshotFreeze, (Exit)&EnemyReaction::exitBoomerangHookshotFreeze);
    mStateMachine.registerState(cRT_ZeroKnockBack, "cRT_ZeroKnockBack", &EnemyReaction::enterZeroKnockBack, &EnemyReaction::executeZeroKnockBack, (Exit)&EnemyReaction::exitZeroKnockBack);
    mStateMachine.registerState(cRT_SmallKnockBack, "cRT_SmallKnockBack", &EnemyReaction::enterSmallKnockBack, &EnemyReaction::executeSmallKnockBack, (Exit)&EnemyReaction::exitSmallKnockBack);
    mStateMachine.registerState(cRT_KnockBack, "cRT_KnockBack", &EnemyReaction::enterKnockBack, &EnemyReaction::executeKnockBack, (Exit)&EnemyReaction::exitKnockBack);
    mStateMachine.registerState(cRT_BigKnockBack, "cRT_BigKnockBack", &EnemyReaction::enterBigKnockBack, &EnemyReaction::executeBigKnockBack, (Exit)&EnemyReaction::exitBigKnockBack);
    mStateMachine.registerState(cRT_IceKnockBack, "cRT_IceKnockBack", &EnemyReaction::enterIceKnockBack, &EnemyReaction::executeIceKnockBack, (Exit)&EnemyReaction::exitIceKnockBack);
    mStateMachine.registerState(cRT_Launch, "cRT_Launch", &EnemyReaction::enterLaunch, &EnemyReaction::executeLaunch, (Exit)&EnemyReaction::exitLaunch);
    mStateMachine.registerState(cRT_LaunchLava, "cRT_LaunchLava", &EnemyReaction::enterLaunch, &EnemyReaction::executeLaunch, (Exit)&EnemyReaction::exitLaunch);
    mStateMachine.registerState(cRT_SinkingSand, "cRT_SinkingSand", &EnemyReaction::enterSinkingSand, &EnemyReaction::executeSinkingSand, (Exit)&EnemyReaction::exitSinkingSand);
    mStateMachine.registerState(cRT_Fall, "cRT_Fall", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallNoStruggle, "cRT_FallNoStruggle", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToWater, "cRT_FallToWater", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToWaterNoStruggle, "cRT_FallToWaterNoStruggle", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToLava, "cRT_FallToLava", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToLavaNoStruggle, "cRT_FallToLavaNoStruggle", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToSinkingSand, "cRT_FallToSinkingSand", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_FallToSinkingSandNoStruggle, "cRT_FallToSinkingSandNoStruggle", &EnemyReaction::enterFall, &EnemyReaction::executeFall, (Exit)&EnemyReaction::exitFall);
    mStateMachine.registerState(cRT_Comeback, "cRT_Comeback", &EnemyReaction::enterComeback, &EnemyReaction::executeComeback, (Exit)&EnemyReaction::exitComeback);
    mStateMachine.registerState(cRT_DalianFaint, "cRT_DalianFaint", &EnemyReaction::enterDalianFaint, &EnemyReaction::executeDalianFaint, (Exit)&EnemyReaction::exitDalianFaint);
    mStateMachine.registerState(cRT_DrinkPurple, "cRT_DrinkPurple", &EnemyReaction::enterDrinkPurple, &EnemyReaction::executeDrinkPurple, (Exit)&EnemyReaction::exitDrinkPurple);
    mStateMachine.registerState(cRT_SpecialDieKnockBack, "cRT_SpecialDieKnockBack", &EnemyReaction::enterSpecialDieKnockBack, &EnemyReaction::executeSpecialDieKnockBack, (Exit)&EnemyReaction::exitSpecialDieKnockBack);
    mStateMachine.registerState(cRT_SandRodFaint, "cRT_SandRodFaint", &EnemyReaction::enterSandRodFaint, &EnemyReaction::executeSandRodFaint, (Exit)&EnemyReaction::exitSandRodFaint);
    mStateMachine.registerState(cRT_ShadowLinkFaint, "cRT_ShadowLinkFaint", &EnemyReaction::enterShadowLinkFaint, &EnemyReaction::executeShadowLinkFaint, (Exit)&EnemyReaction::exitShadowLinkFaint);
    mStateMachine.registerState(cRT_IceBreak, "cRT_IceBreak", &EnemyReaction::enterIceBreak, &EnemyReaction::executeIceBreak, (Exit)&EnemyReaction::exitIceBreak);
    mStateMachine.registerState(cRT_HammerBreak, "cRT_HammerBreak", &EnemyReaction::enterHammerBreak, &EnemyReaction::executeHammerBreak, (Exit)&EnemyReaction::exitHammerBreak);
    mStateMachine.registerState(cRT_HammerFlatDie, "cRT_HammerFlatDie", &EnemyReaction::enterHammerFlatDie, &EnemyReaction::executeHammerFlatDie, (Exit)&EnemyReaction::exitHammerFlatDie);
    mStateMachine.change(cRT_None);
}
