bool EnemyNuranuru::onCollide(ContactInfo* contact)
{
    if (mStateMachine.mState == cState_Walk) {
        updateDirections();
        if (mTurnWaitTimer.mTime < mTurnWaitTimer.mDuration) {
            mTurnWaitTimer.mTime++;
        } else if (mForward.x * contact->mNormal.x + mForward.y * contact->mNormal.y + mForward.z * contact->mNormal.z < -0.95f) {
            // Straight into a wall: on to any of the other three directions.
            u32 angle = (mDirection << 30) + 0x40000000 + getRandom()->getU32(0x80000000);
            mDirection = (angle + 0x20000000) >> 30;
            makeVector(&mDirectionVector, mDirection << 30, 1.0f);
            mDirectionVector.y = 0.0f;
            mDirectionVector.normalize();
            mTurnWaitTimer.start(120);
        }
    }
    return EnemyBase::onCollide(contact);
}
