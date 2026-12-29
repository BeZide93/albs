AreaEventTalk::AreaEventTalk(ActorParam* param)
    : TalkActor(param, 0xB),
      mShape(createShape(0)),
      mEndDelegate(this, &AreaEventTalk::onAreaTalkEnd),
      mAreaTalker(this),
      mIsTalkWanted(false)
{
    mShape->update();
    mSoundDelegate = AreaEventTalkSoundDelegate(this, &AreaEventTalk::applySoundArg);
    mActorDelegate = AreaEventTalkActorDelegate(this, &AreaEventTalk::isLinkedActor);
    mAreaTalkEvent.mActorCallback = (S_C_006EE328_1C*)&mActorDelegate;
    mAreaTalkEvent.mEndCallback = (EventCallback*)&mEndDelegate;

    mStateMachine.initialize(this, 4);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &AreaEventTalk::executeWait, NULL);
    mStateMachine.registerState(cState_Start, "cState_Start", NULL, &AreaEventTalk::executeStart, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", NULL, &AreaEventTalk::executeEvent, NULL);
    mStateMachine.registerState(cState_End, "cState_End", NULL, &AreaEventTalk::executeEnd, NULL);
    mStateMachine.change(cState_Wait);
    registerEventReceiver();
}
