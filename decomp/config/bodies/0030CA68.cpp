void FlowPlayer::warpToRail(s32 rail, s32 isAtEnd, s32 actor)
{
    if (actor == 100) {
        if (!sMapMgr->hasRails()) return;
        Rail* railData = ((sead::PtrArray<Rail>*)sMapMgr->getRails())->at(rail);
        if (railData == NULL || railData->mPoints.mPtrs == NULL) return;
        s32 index = isAtEnd ? railData->mPoints.mPtrNum - 1 : 0;
        RailPoint* point = railData->mPoints.at(index);
        if (point == NULL) return;
        sead::Vector3f position = point->mPosition;
        sPlayerMgr->setPosition(&position, *sPlayerMgr->mPlayerAngle);
    } else {
        TalkActor* talkActor = sead::DynamicCast<TalkActor>(findActor(actor));
        if (talkActor != NULL) talkActor->warpToRail((u8)rail, isAtEnd != 0);
    }
}
