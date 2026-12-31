// The nearest of the eight directions.
static s32 roundToDirection(s32 angle)
{
    return (u32)(angle + degToAngle(22.5f)) >> 29 << 29;
}

void PlayerStateDamage::enter(PlayerStateChange* change)
{
    const PlayerDamageArg* arg = (const PlayerDamageArg*)change->mArg;

    mPlayer->throwCarried(&sead::Vector3f::zero, 0);
    mStateMgr->stopBlinking();
    mModel->stopGlow();
    mModel->setFace(2);
    mVelocity->x = 0.0f;
    mVelocity->z = 0.0f;
    mStartHeight = mPosition->y;
    mIsBlinkOff = arg->mIsBlinkOff;
    mIsHarmless = arg->mIsHarmless;
    f32 speed = arg->mSpeed;
    f32 upSpeed = 0.0f;
    mIsFromTornade = false;
    mBounceFrames = 0;
    if (change->mPrevGroup == cPlayerStateGroup_Tornade && change->mPrevState != cPlayerState_TornadeWinded) {
        speed = 0.0f;
        upSpeed = 0.3f;
        mIsFromTornade = true;
    }
    mTargetAngle = *mAngle;

    switch (change->mState) {
    case cPlayerState_DamageNormalF:
    case cPlayerState_DamageMiddleF:
    case cPlayerState_DamageSwimF:
    case cPlayerState_DamageFireF:
        mTargetAngle = arg->mAngle;
        moveByAngle(mVelocity, arg->mAngle, -speed);
        mVelocity->y += upSpeed;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageNormalB:
    case cPlayerState_DamageMiddleB:
    case cPlayerState_DamageSwimB:
    case cPlayerState_DamageFireB:
        mTargetAngle = arg->mAngle;
        moveByAngle(mVelocity, arg->mAngle, speed);
        mVelocity->y += upSpeed;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageBigF:
        mTargetAngle = arg->mAngle;
        mKnockDown.start(false, speed);
        mVelocity->y += upSpeed;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageBigB:
        mTargetAngle = arg->mAngle;
        *mAngle = roundToDirection(*mAngle);
        mKnockDown.start(true, speed);
        mVelocity->y += upSpeed;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageFall:
        sLightMgr->mIsJumpingToPlayer = true;
        mModel->setFace(1);
        unk97 = 1;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->addLife(-2, 1);
        func_004EB77C(sSoundMgr);
        sSoundMgr->playSystemSE("SE_PV_FALL", NULL);
        sSoundMgr->playSystemSE("SE_PL_FALL_VALLEY", NULL);
        break;
    case cPlayerState_DamageDrown:
        mModel->setFace(5);
        unk97 = 1;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->addLife(-2, 1);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_DROWN", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_DROWN", NULL);
        break;
    case cPlayerState_DamageSandDrown:
        mModel->setFace(5);
        unk97 = 1;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->addLife(-2, 1);
        mVelocity->y = 0.0f;
        mPlayer->setSilhouetteEnabled(false);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_DROWN_SAND", NULL);
        sSoundMgr->playSystemSE("SE_PL_DROWN_SAND", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_DROWN_SAND", NULL);
        break;
    case cPlayerState_DamageLavaFall:
        sLightMgr->mIsJumpingToPlayer = true;
        mModel->setFace(5);
        unk97 = 0;
        if (!mStateMgr->mModelEffect.mIsInvincible) mPlayer->addLife(-2, 1);
        mLavaFrames = 0;
        mCameraOffset = mPosition->z - sCameraMgr->mCamera->mAt.z;
        mCameraSpring.mValue = 0.0f;
        mCameraSpring.mVelocity = 0.0f;
        if (sCameraMgr->mCamera->mPosition.y - mPosition->y < 20.0f) mIsLavaJumpLow = true;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_LAVA", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_FIRE", NULL);
        break;
    case cPlayerState_DamageBiriBiri:
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_ELEC", NULL);
        if (!mIsHarmless) sSoundMgr->playRandomVoice("SE_PV_DAMAGE_ELEC", NULL);
        break;
    case cPlayerState_DamagePiyori:
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_FAINT", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_FAINT", NULL);
        mTargetAngle = arg->mAngle;
        moveByAngle(mVelocity, arg->mAngle, -speed);
        if (!mIsHarmless) mModel->startGlow();
        break;
    case cPlayerState_DamageBoyoyon:
        mTargetAngle = arg->mAngle;
        *mAngle = roundToDirection(*mAngle);
        mBounceFrames = 0;
        makeVector(&mBounceVelocity, mTargetAngle, speed * -1.5f);
        mVelocity->y += upSpeed;
        mCanFlutter = arg->mCanFlutter;
        if (!mIsHarmless) {
            sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
        }
        break;
    case cPlayerState_DamageFirePillar:
        mVelocity->y = 0.67f;
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_FIRE", NULL);
        if (!mIsHarmless) sSoundMgr->playRandomVoice("SE_PV_DAMAGE_FIRE", NULL);
        break;
    case cPlayerState_DamageHammer:
        mVelocity->y = 0.55f;
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        mModel->setFace(1);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
        if (!mIsHarmless) sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
        break;
    case cPlayerState_DamageTornade:
        mVelocity->y = 0.675f;
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        mModel->setFace(4);
        sSoundMgr->playSystemSE("SE_PL_TORNADE_DRIVE_UP", NULL);
        if (!mIsHarmless) {
            sSoundMgr->playSystemSE("SE_PL_DAMAGE", NULL);
            sSoundMgr->playRandomVoice("SE_PV_DAMAGE", NULL);
            mModel->startGlow();
        }
        break;
    case cPlayerState_DamageTornadeWait:
        mModel->setFace(2);
        break;
    case cPlayerState_DamageBoomerangPull:
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        mPullingActorId = arg->mActorId;
        mModel->setFace(1);
        break;
    case cPlayerState_DamageIce:
        mModel->mUpperAnim.setSpeed(0.0f);
        mModel->mLowerAnim.setSpeed(0.0f);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_ICE", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_ICE", NULL);
        break;
    case cPlayerState_DamageGrab:
        sSoundMgr->playRandomVoice("SE_PV_GRABED", NULL);
        break;
    case cPlayerState_DamageGrabLikeLike:
        sSoundMgr->playRandomVoice("SE_PV_GRABED", NULL);
        mLikeLikeDamage = arg->mLikeLikeDamage;
        break;
    case cPlayerState_DamageBelchLikeLike:
        mVelocity->y += 0.65f;
        sCameraMgr->shake(4);
        mModel->setFace(1);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_BELCH", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_BELCH", NULL);
        mPlayer->addLife(mPlayer->getDamage(-mLikeLikeDamage), 1);
        break;
    case cPlayerState_DamageChewUpLikeLike:
        *mAngle = 0;
        mModel->setFace(1);
        sSoundMgr->playSystemSE("SE_PL_DAMAGE_CHEW_UP", NULL);
        sSoundMgr->playRandomVoice("SE_PV_DAMAGE_CHEW_UP", NULL);
        break;
    case cPlayerState_DamageShield:
        moveByAngle(mVelocity, arg->mAngle, -speed);
        mVelocity->y += upSpeed;
        mTargetAngle = roundToDirection(*mAngle);
        mPlayer->onShieldGuard();
        mModel->setFace(0);
        mWasShieldDamage = change->mPrevState == cPlayerState_DamageShield;
        break;
    case cPlayerState_DamageSceneChange:
        mIsReturnWanted = false;
        mIsStageChanging = false;
        break;
    }

    if (mPlayer->isDead()) {
        switch (change->mState) {
        case cPlayerState_DamageFall:
        case cPlayerState_DamageDrown:
        case cPlayerState_DamageSandDrown:
        case cPlayerState_DamageLavaFall:
        case cPlayerState_DamageFirePillar:
        case cPlayerState_DamageTornade:
        case cPlayerState_DamageBelchLikeLike:
            break;
        default:
            mVelocity->y = 0.0f;
            break;
        }
    }
}
