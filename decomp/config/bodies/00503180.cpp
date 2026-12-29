bool TalkEvent::requestTalk(Talker* talker, u8* option, sead::SafeString* label)
{
    if (sEventMgr == NULL || !sEventMgr->request(this, false)) return false;
    mTalker = talker;
    if (talker != NULL) {
        talker->mFlowPlayer = &mFlowPlayer;
        if (label == NULL) label = talker->getActor()->mModelName;
    }
    mStartLabel = *label;
    mFlowPlayer.mReplacesMainTalker = *(bool*)option;
    return true;
}
