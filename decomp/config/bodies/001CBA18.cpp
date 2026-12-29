NpcHintGhost::NpcHintGhost(ActorParam* param)
    : NpcHintGhostStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    initAnim(6, 0, "NPC\203\124\203\223\203\166\203\213" /* NPCサンプル */, &sNpcHintGhostAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 9;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcHintGhost::enterWait, &NpcHintGhost::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcHintGhost::enterWalk, &NpcHintGhost::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcHintGhost::enterEvent, &NpcHintGhost::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcHintGhost::enterEventEnd, &NpcHintGhost::executeEventEnd, &NpcHintGhost::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcHintGhost::enterHide, &NpcHintGhost::executeHide, &NpcHintGhost::exitHide);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &NpcHintGhost::enterDisappear, &NpcHintGhost::executeDisappear, NULL);
    mStateMachine.registerState(cState_DisappearWait, "cState_DisappearWait", &NpcHintGhost::enterDisappearWait, &NpcHintGhost::executeDisappearWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &NpcHintGhost::enterAppear, &NpcHintGhost::executeAppear, NULL);
    mStateMachine.registerState(cState_EventFlagWait, "cState_EventFlagWait", &NpcHintGhost::enterEventFlagWait, &NpcHintGhost::executeEventFlagWait, NULL);
    mFirstState = 8;
    disableCollision();
    if (!sPlayerMgr->isUsingHintGlasses()) {
        changeState(6, 0);
    } else {
        changeState(0, 0);
        mFirstState = 0;
    }
    setParam(&sNpcHintGhostParam);
    updateModel();
    s32 fileLength = param->getModelNameFile(&mMessageFile);
    s32 labelLength = param->getModelNameLabel(&mMessageLabel);
    if (fileLength < 0) {
        if (labelLength >= 0) {
            *((char*)mMessageFile.mStringTop) = 0;
            goto L1C9;
        }
    } else if (labelLength >= 0) {
        goto L1C9;
    }
    mMessageFile.copy("Common");
    mMessageLabel.copy("cmn_debug_goal_on");
L1C9:;
    mNpcFlags |= 0x450;
    sIsHintGhostTalking = false;
}
