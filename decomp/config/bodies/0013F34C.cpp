static RailPoint* pointOf(const Rail* rail, s32 index)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(index) : NULL;
}

void ObjGoroIwa::enterWait()
{
    mIsStopped = true;
    mPrevPosition = mSegmentEnd;
    mPosition = mSegmentEnd;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsVisible = false;
    mModel->setVisible(false);
    mCollider->mIsEnabled = false;
    mShadow->setVisible(false);
    mPointIndex++;
    if (mPointIndex == mRail->mPoints.mPtrNum) {
        restart();
    } else {
        const RailPoint* point = pointOf(mRail, mPointIndex);
        if (point != NULL) {
            mCounter = point->mArgs[1];
        } else {
            mIsDead = true;
        }
    }
    endTwinkle(false);
}
