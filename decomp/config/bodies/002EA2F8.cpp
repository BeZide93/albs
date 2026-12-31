void EnemyMediumGanon::executeAppear2nd()
{
    Actor* trident = sActorMgr->mTable.findById(mTridentId);
    if (trident != NULL) trident->mFlags |= 2;
    if (mStateMachine.mTimer == 10) sSoundMgr->restartLocationBgm();
    bool isEventEnd = mEvent.updateEntry();
    bool avoidsPlayer = false;
    switch (mStep) {
    case 0:
        if (!isAnimFrame(110.0f)) return;
        mStep++;
        mFloatRate = 0.0f;
        mCameraAddDistance = 0.0f;
        break;
    case 1: {
        f32 framesLeft = getAnimFrameMax() - getAnimFrame();
        if (framesLeft > 0.0f) {
            s32 frames = (s32)framesLeft;
            if (frames < 1) frames = 1;
            mFloatHeight += (4.0f - mFloatHeight) * (1.0f / frames);
        } else {
            mFloatHeight = 4.0f;
        }
        if (isAnimEnd()) {
            playAnim(24, -1, 0);
            mStateTimer.start(60);
            mStep++;
        }
        break;
    }
    case 2:
        if (mStateTimer.mTime < mStateTimer.mDuration) {
            mStateTimer.mTime++;
        } else {
            mEvent.endEntry();
            mStateTimer.start(30);
            mStep++;
            ActorBase** tag = sActorMgr->findNextActor(cActorId_TagCameraVsGanon, sActorMgr->mTable.mActors);
            if (tag != sActorMgr->mTable.mEnd && *tag != NULL) mCameraTagId = (*tag)->mId;
        }
        break;
    case 3: {
        if (isEventEnd) {
            mFlags &= ~2;
            mEvent.mCameraEvent->mPriority = 6;
            mStateMachine.change(cState_RallyWait);
        }
        if (mStateTimer.mTime < mStateTimer.mDuration) mStateTimer.mTime++;
        f32 rate;
        if (mStateTimer.mDuration == 0 || mStateTimer.mTime == 0) {
            rate = 0.0f;
        } else if (mStateTimer.mTime >= mStateTimer.mDuration) {
            rate = 1.0f;
        } else {
            rate = mStateTimer.mTime * mStateTimer.mRate;
        }
        sead::Vector3f toPlayer;
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        toPlayer.x += 4.0f;
        toPlayer.z += -1.0f;
        toPlayer.y = 0.0f;
        clampToCircle(&toPlayer, (sead::Vector3f*)&sead::Vector3f::zero, 2.0f);
        mVelocity.setMulAdd((1.0f - rate) * 0.015f, toPlayer, mVelocity);
        avoidsPlayer = true;
        break;
    }
    default:
        return;
    }
    updateRallyMove(avoidsPlayer);
}
