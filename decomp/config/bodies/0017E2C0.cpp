NpcFairyBig::NpcFairyBig(ActorParam* param)
    : NpcFairyBigStateBase(param, 0, -1, &sNpcFairyBigModelInfo)
{
    unk98C = 0;
    mRemedyEffect.mEvent = NULL;
    mRemedyPosition.x = 0.0f;
    mRemedyPosition.y = 0.0f;
    mRemedyPosition.z = 0.0f;
    mAlpha = 1.0f;
    mFadeFrames = 0;
    mDisappearFrames = 0;
    mFadeTimer = 0;
    mTalkActionTimer = 0;
    mIsDisappearing = false;
    createExtraAnimator(1, &sNpcFairyBigExtraAnimNames[0], 1, 0.0f);
    mExtraAnimator->mTracks->mSpeed = 0.0f;
    initAnim(5, 0, "\221\345\227\144\220\270" /* 大妖精 */, &sNpcFairyBigAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcFairyBig::enterWait, &NpcFairyBig::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcFairyBig::enterWalk, &NpcFairyBig::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcFairyBig::enterEvent, &NpcFairyBig::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcFairyBig::enterEventEnd, &NpcFairyBig::executeEventEnd, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcFairyBig::enterHide, &NpcFairyBig::executeHide, &NpcFairyBig::exitHide);
    mStateMachine.registerState(cState_CheckPlayer, "cState_CheckPlayer", &NpcFairyBig::enterCheckPlayer, &NpcFairyBig::executeCheckPlayer, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcFairyBig::enterEventEnd, &NpcFairyBig::executeEventEnd, NULL);    // a second time, as in the game
    changeState(5, 0);
    mFirstState = 6;
    setParam(&sNpcFairyBigParam);
    updateModel();
    mNpcFlags = mNpcFlags & ~8 | 64;
}
