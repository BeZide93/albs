extern f32 sSinCosTable[];

static f32 sinOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[0] + entry[1] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

static f32 cosOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[2] + entry[3] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

static bool isInWater(const PlayerMover* mover)
{
    return (mover->mGround.mCodes & 0x80) && mover->mGround.mMaterial == cMaterial_Water;
}

static bool isOnGround(const PlayerMover* mover)
{
    return (mover->mGround.mFlags & 1) || (mover->mGround.mFlags & 8) || mover->mCountsAsOnGround;
}

// An edge that the player can climb out at.
static bool isLedge(const PlayerPathCheck& check)
{
    return check.mMaterial == cMaterial_Jump && (check.mAttribute & 0x1F) == 2;
}

static bool isWayBlocked(PlayerStateSwim* state, PlayerPathCheck* check)
{
    return state->isPathBlocked(check, state->mAngle, 0.5f, 0.1f);
}

static void walkOn(PlayerStateSwim* state)
{
    state->changeState(state->mInput->mStickPower > 0.0f ? cPlayerState_Move : cPlayerState_Wait);
}

static void climbOut(PlayerStateSwim* state, const PlayerPathCheck& check)
{
    state->mTargetAngle = angleOf(check.mNormal) + 0x80000000;
    state->mMover->mIsBodyCheckEnabled = false;
    state->changeState(cPlayerState_SwimLand);
}

// Goes where the stick points; returns how fast.
static f32 swimByStick(PlayerStateSwim* state)
{
    s32 angle = state->mInput->getStickAngle(*state->mAngle);
    approach(state->mAngle, angle, 0.125f);
    f32 speed = state->mInput->mStickPower * 0.075f;
    f32 sin;
    f32 cos;
    sinCos(&sin, &cos, angle);
    state->mMoveInput->x = speed * sin;
    state->mMoveInput->z = speed * cos;
    return speed;
}

void PlayerStateSwim::execute(PlayerStateId state, bool isInEvent)
{
    switch (state) {
    case cPlayerState_SwimWait: {
        if (!isInWater(mMover) && isOnGround(mMover) && (u32)mStateMgr->mStateTimer >= 15) {
            walkOn(this);
            break;
        }
        mStateMgr->mAction.mKind = cPlayerAction_Swim;
        if (swimByStick(this) != 0.0f) sSoundMgr->playPlayerSE("SE_PL_SWIM_WAVE", NULL);

        // Who swims against a ledge for ten frames climbs out.
        PlayerPathCheck check(*mAngle);
        if (mInput->mStickPower > 0.8f && isWayBlocked(this, &check)) {
            if (mLedgeFrames == -1 ? isLedge(check) : mLedgeFrames >= 0) {
                mLedgeFrames++;
                if (mLedgeFrames >= 10) {
                    climbOut(this, check);
                    break;
                }
            }
        }

        if (mInput->mPad->mPadTrig & 2) {
            changeState(cPlayerState_SwimAccel);
        } else if (mInput->mPad->mPadTrig & 1) {
            changeState(cPlayerState_SwimDive);
        } else {
            f32 speed = __builtin_sqrtf(mVelocity->x * mVelocity->x + mVelocity->z * mVelocity->z);
            f32 animSpeed = 1.0f + speed * 10.0f;
            mModel->mUpperAnim.setSpeed(animSpeed);
            mModel->mLowerAnim.setSpeed(animSpeed);
        }
        break;
    }

    case cPlayerState_SwimAccel: {
        if (!isInWater(mMover) && isOnGround(mMover)) {
            walkOn(this);
            break;
        }
        mStateMgr->mAction.mKind = cPlayerAction_Swim;
        mMover->mWaterGripRate = 5.0f;
        if ((u32)mStateMgr->mStateTimer < 5) {
            PlayerPathCheck check(*mAngle);
            if (isWayBlocked(this, &check) && isLedge(check)) {
                climbOut(this, check);
                break;
            }
        }
        if (mInput->mPad->mPadTrig & 1) {
            changeState(cPlayerState_SwimDive);
            break;
        }

        bool isPushed = false;
        if (mAccelFrames > 0) {
            mAccelFrames--;
            sead::Vector3f push = { sinOf(*mAngle) * 0.0125f, 0.0f, cosOf(*mAngle) * 0.0125f };
            if (mIsFromDash) push.setMul(push, 1.4f);
            mVelocity->setAdd(*mVelocity, push);
            isPushed = true;
        }
        if (mAccelFrames == 0 && (u32)mStateMgr->mStateTimer > 28) {
            changeState(cPlayerState_SwimWait);
            break;
        }
        if (!isPushed && !mIsFromDash) swimByStick(this);
        break;
    }

    case cPlayerState_SwimLand:
        approach(mAngle, mTargetAngle, 0.1f);
        mMover->mIsBodyCheckEnabled = false;
        if ((u32)mStateMgr->mStateTimer < 11) {
            sead::Vector3f push = { 0.0f, 0.042f, 0.0f };
            mVelocity->setAdd(*mVelocity, push);
        } else if ((u32)mStateMgr->mStateTimer < 21) {
            sead::Vector3f push = { sinOf(*mAngle) * 0.009f, 0.011f, cosOf(*mAngle) * 0.009f };
            mVelocity->setAdd(*mVelocity, push);
        }
        if (isOnGround(mMover) && (u32)mStateMgr->mStateTimer >= 21) {
            mMover->mIsBodyCheckEnabled = true;
            if (isInWater(mMover)) {
                changeState(cPlayerState_SwimWait);
            } else {
                walkOn(this);
            }
        }
        break;

    case cPlayerState_SwimDive:
        if (mModel->mUpperAnim.isFinished()) {
            changeState(cPlayerState_SwimWait);
        } else if (!isInWater(mMover)) {
            walkOn(this);
        } else {
            if ((u32)mStateMgr->mStateTimer < 200) swimByStick(this);
            mMover->mGripRate = 0.2f;
        }
        break;

    case cPlayerState_SwimFlowing:
        approach(mAngle, mTargetAngle, 0.02f);
        sSoundMgr->playPlayerSE("SE_PL_DRIFT", NULL);
        if (mMover->mIsFlowing) {
            mTargetAngle = angleOf(mMover->mPushVelocity);
            mStateMgr->mModelEffect.mFrames = 0;
        } else if (mStateMgr->mModelEffect.mFrames > 5) {
            if (isInWater(mMover)) {
                changeState(cPlayerState_SwimWait);
            } else {
                walkOn(this);
            }
        }
        break;
    }
}
