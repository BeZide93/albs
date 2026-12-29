void PlayerAnim::update(PlayerWallInfo* wallInfo, s8 isPaused)
{
    enum { cAnim_None = -1, cAnim_Unchanged = -2 };

    bool isNew = false;
    if (mIsRestarted || (mNextAnim != cAnim_Unchanged && mNextAnim != mAnim)) {
        if (mNextAnim != cAnim_None) {
            const PlayerAnimInfo& info = sPlayerAnimInfos[mNextAnim];
            AnimRequest request;
            request.mTrackNum = 0;
            request.mTrackNumMax = 3;
            request.mTracks = request.mTrackBuffer;
            request.mKeepsPrevMoving = false;
            request.mBlendFrames = mBlendFrames;
            AnimRequestTrack& track = request.mTracks[request.mTrackNum++];
            track.mAnim = mNextAnim;
            track.mStartFrame = info.mStartFrame >= 0.0f ? info.mStartFrame : 0.0f;
            track.mSpeed = info.mSpeed;
            track.mEndFrame = info.mEndFrame >= 0.0f ? info.mEndFrame : -1.0f;
            track.mWeight = 1.0f;
            track.mLoops = info.mLoops;
            if (!mIsBlended) request.mBlendFrames = 0;
            mAnimator->setRequest(&request);

            if (mEventPlayer != NULL) {
                if ((sLowerBodyEventNameGuard & 1) == 0 && __cxa_guard_acquire(&sLowerBodyEventNameGuard) != 0) {
                    new (&sLowerBodyEventName) sead::FixedSafeString<64>;
                }
                if (mIsUpperBody) {
                    f32 frame = request.mTracks[0].mStartFrame;
                    mEventPlayer->playEvents(getPlayerAnimName(mNextAnim)->cstr(), 0, frame);
                } else {
                    sLowerBodyEventName = "btm_";
                    sLowerBodyEventName.append(*getPlayerAnimName(mNextAnim));
                    f32 frame = request.mTracks[0].mStartFrame;
                    mEventPlayer->playEvents(sLowerBodyEventName.cstr(), 1, frame);
                }
            }
        } else {
            AnimRequest request(cAnim_None, 10, false);
            mAnimator->setRequest(&request);
        }
        mAnim = mNextAnim;
        isNew = true;
    }

    if (!isPaused) mAnimator->update();
    if (mEventPlayer != NULL) mEventPlayer->update(!mIsUpperBody, mAnimator->mTracks[0].mFrame);

    // As a painting the player moves on every second frame only, twice as far.
    f32 speed = mAnimator->mTracks[0].mSpeed;
    if (wallInfo->mScale == 0.0f) {
        if (isNew) {
            mWallFrames = 0;
        } else {
            mWallFrames++;
            mAnimator->mTracks[0].mSpeed = (mWallFrames & 1) != 0 ? 0.0f : speed * 2.0f;
        }
    }
    mNextAnim = (PlayerAnimId)cAnim_Unchanged;
    mIsRestarted = false;
    mIsBlended = false;
    mAnimator->apply(mModel, 0);
    mAnimator->mTracks[0].mSpeed = speed;
}
