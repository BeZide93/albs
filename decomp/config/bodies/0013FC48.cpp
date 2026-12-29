static RailPoint* pointOf(const Rail* rail, s32 index)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(index) : NULL;
}

void ObjGoroIwa::restart()
{
    endTwinkle(false);
    const RailPoint* point = pointOf(mRail, 0);
    if (point == NULL) {
        mIsDead = true;
        return;
    }
    mIsStill = true;
    sead::Vector3f start = point->mPosition;
    start.y += mRadius;
    mPrevPosition = start;
    mPosition = start;
    mSegmentStart = start;
    mPointIndex = 1;
    if ((u16)mArgs[2] != 0) {
        mStateMachine.change(cState_Wait2);
        return;
    }
    mStateMachine.change(cState_RailTrail);
    if ((u16)mArgs[3] != 0) {
        mWaitsForPlayer = true;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    } else {
        sead::Vector3f velocity;
        velocity.setMul(mRailDirection, mRollParam->mStartSpeed);
        mVelocity = velocity;
    }
}
