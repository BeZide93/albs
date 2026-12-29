NpcFairyBigRupee::NpcFairyBigRupee(ActorParam* param)
    : NpcFairyBigRupeeStateBase(param, 5, -1, &sNpcFairyBigRupeeModelInfo)
{
    mCureEffect.mEvent = NULL;
    mRandom.init();
    mAlpha = 0.0f;
    mStartRupeeNum = 0;
    mHealLife = 0;
    mAction = (FairyRupeeAction)255;
    mPayStep = 0;
    mCanStartTalk = true;
    mIsCameraMoving = false;
    unk9C0 = 0;
    createExtraAnimator(2, &sNpcFairyBigRupeeExtraAnimNames[0], 1, 0.0f);
    mExtraAnimator->mTracks->mSpeed = 0.0f;
    initAnim(4, 0, "\203\213\203\163\201\133\221\345\227\144\220\270" /* ルピー大妖精 */, &sNpcFairyBigRupeeAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcFairyBigRupee::enterWait, &NpcFairyBigRupee::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcFairyBigRupee::enterWalk, &NpcFairyBigRupee::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcFairyBigRupee::enterEvent, &NpcFairyBigRupee::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcFairyBigRupee::enterEventEnd, &NpcFairyBigRupee::executeEventEnd, &NpcFairyBigRupee::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcFairyBigRupee::enterHide, &NpcFairyBigRupee::executeHide, &NpcFairyBigRupee::exitHide);
    mStateMachine.registerState(cState_CheckPlayer, "cState_CheckPlayer", &NpcFairyBigRupee::enterCheckPlayer, &NpcFairyBigRupee::executeCheckPlayer, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcFairyBigRupee::enterHide, &NpcFairyBigRupee::executeHide, NULL);    // a second time, as in the game
    if (sEventMgr->isFlagOn(0x3B4)) mFirstState = 6;
    changeState(mFirstState, 0);
    EventPlayerArg arg(Actor::getEventPlayerName()->cstr(), this);
    arg.mVariation = 0;
    createEventPlayerFromArg(&arg, NULL);
    setParam(&sNpcFairyBigRupeeParam);
    hide();
    updateModel();
    mNpcFlags = mNpcFlags & ~8 | 64;
}
