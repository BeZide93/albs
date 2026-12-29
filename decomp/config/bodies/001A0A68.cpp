static f32 sinOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[0] + entry[1] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

void EnemyDegTail::calc()
{
    if (mPartAnim != 3 && mLife > 0) {
        mTrailIndex++;
        if ((u32)mTrailIndex >= 100) mTrailIndex = 0;
    }
    if (updateDamage()) {
        if (mReaction->mStateMachine.mState != 0) {
            mStateMachine.change(cState_Reaction);
        } else if (mHit->mKindMask != 0) {
            bool isDamaged = false;
            switch ((s32)mHit->mKind) {
            case cHitKind_Sword:
                if (mShakeSize == 0.0f) {
                    sPlayerMgr->startSwordRecoil(&mPosition, false, 0.7f);
                    if (!isPlayingSE("SE_EN_DAMAGE")) {
                        playReflectSound(mHit->mKind, 0);
                        showHit(mHit, 8, 1, 1);
                    }
                }
                break;
            case cHitKind_Net:
                if (mHitCooldown == 0 && mShakeSize == 0.0f) {
                    sPlayerMgr->startNetRecoil(&mPosition, 0.7f);
                    if (!isPlayingSE("SE_EN_DAMAGE")) {
                        playReflectSound(mHit->mKind, 0);
                        showHit(mHit, 8, 1, 1);
                    }
                }
                break;
            case cHitKind_Hammer:
            case 18:
                if (mHitCooldown == 0 && mStateMachine.mState == cState_Move) {
                    mIsShortStun = false;
                    playSE("SE_DegTail_DRIVE_UP", NULL);
                    mStateMachine.change(cState_Stun);
                }
                break;
            case cHitKind_ShockWave:
            case cHitKind_Bomb:
                if (mHitCooldown == 0 && mStateMachine.mState == cState_Move) {
                    mIsShortStun = true;
                    playSE("SE_DegTail_DRIVE_UP_S", NULL);
                    mStateMachine.change(cState_Stun);
                }
                break;
            case 16:
                playSE(mLife > 0 ? "SE_DegTail_V_DAMAGE" : "SE_Togegoma_V_DIE", NULL);
                createReactCutEffect_002B1510(&mSegmentPositions[3], 0.0f);
                stopReflectSounds();
                mStateMachine.change(cState_Reaction);
                isDamaged = true;
                break;
            }
            if (!isDamaged) {
                if (mShakeSize == 0.0f) {
                    mShakeSize = 0.12f;
                    mShakeTimer.start(10);
                }
                if (mHitCooldown == 0) mHitCooldown = 8;
            }
        }

        checkSegmentHits();
        if (mHitCooldown != 0) {
            mHitCooldown--;
            mHit->mDamage = 0;
        }
        mStateMachine.execute();
        if (mIgnoresCode6 && !mTouchesCode6) mIgnoresCode6 = false;
        move();
        mWallAngleSum = 0;
        mWallContactNum = 0;
        mTouchesCode6 = false;
        updateCollision();
        updateModel(NULL, 0);

        if (mShakeSize != 0.0f) {
            f32 scale = 1.3f + sinOf(mShakeTimer.mTime * 0x238E38C0) * mShakeSize;
            getActorId();
            mShakeSize *= 0.99f;
            if (mShakeTimer.mTime < mShakeTimer.mDuration) mShakeTimer.mTime++;
            if (mShakeTimer.mTime >= mShakeTimer.mDuration) mShakeSize = 0.0f;
            mModel->mFlags |= 0x40000000;
            mModel->mScale.x = scale;
            mModel->mScale.y = scale;
            mModel->mScale.z = scale;
            mModel->updateMatrix();
        }
        if (!mIsShortStun && mStunStateTimer.mTime > 150) {
            // The end of the stun is near: it shakes from side to side.
            sead::Vector3f offset;
            offset.x = sinOf(mStunStateTimer.mTime * 0x238E38C0) * 0.1f;
            offset.y = 0.0f;
            offset.z = 0.0f;
            rotateY(&offset, mAngle);
            sead::Vector3f position;
            position.setAdd(mPosition, offset);
            mModel->mFlags |= 0x40000000;
            makeMatrixY(&mModel->mMatrix, mAngle, &position);
            mModel->updateMatrix();
        }
    }
    updateSegments();
}
