NpcZoraQueenSmall::NpcZoraQueenSmall(ActorParam* param)
    : NpcZoraQueenSmallStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1}))
{
    f32 x;
    s32 v13;
    mUsesNpcRange = true;
    mKind = 0;
    mKind = (u16)mArgs[3];
    initAnimInOwnHeap(4, 0, "\203\135\201\133\203\211\217\227\211\244(\217\254)" /* ゾーラ女王(小) */, &sNpcZoraQueenSmallAnimTable[0]);
    setParam(&sNpcZoraQueenSmallParam);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcZoraQueenSmall::enterWait, &NpcZoraQueenSmall::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcZoraQueenSmall::enterWalk, &NpcZoraQueenSmall::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcZoraQueenSmall::enterEvent, &NpcZoraQueenSmall::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcZoraQueenSmall::enterEventEnd, &NpcZoraQueenSmall::executeEventEnd, &NpcZoraQueenSmall::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcZoraQueenSmall::enterHide, &NpcZoraQueenSmall::executeHide, &NpcZoraQueenSmall::exitHide);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &NpcZoraQueenSmall::enterIdle, &NpcZoraQueenSmall::executeIdle, NULL);
    if (mKind == 0xA) {
        initSage();
        changeState(0, 0);
        mFirstState = 0;
    } else {
        changeState(5, 0);
        if (!sEventMgr->isFlagOn(0x144)) {
            mModel->setVisible(false);
            mUsesNpcRange = false;
        }
        mNpcFlags |= 16;
        sead::SafeString* modelName = param->mModelName;
        if (!modelName || modelName->isEqual("Invalid")) {
            v13 = 1;
        } else {
            v13 = 0;
        }
        if (v13 == 0) {
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            model->mScale.x = 1.2f;
            model->mScale.y = 1.2f;
            model->mScale.z = 1.2f;
        } else {
            ActorModel* model2 = mModel;
            if (sStageMgr->mLocation.mCourse == cCourse_CaveLight) {
                model2->mFlags |= 0x40000000;
                model2->mScale.x = 1.3f;
                model2->mScale.y = 1.3f;
                model2->mScale.z = 1.3f;
            } else {
                model2->mFlags |= 0x40000000;
                model2->mScale.x = 1.0f;
                model2->mScale.y = 1.0f;
                model2->mScale.z = 1.0f;
            }
        }
    }
    if (mKind == 0xA) setShapeRadius(mInteractShape, 2.0f);
    updateModel();
}
