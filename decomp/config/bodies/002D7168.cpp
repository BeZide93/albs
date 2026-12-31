
static void playAnim(PlayerModel* model, PlayerAnimId anim, bool isBlended, s32 blendFrames)
{
    model->mUpperAnim.play(anim, true, isBlended, blendFrames);
    model->mLowerAnim.play(anim, true, isBlended, blendFrames);
}

static void emitEffect(const EventPlayer& events, const char* name)
{
    if (events.mEffects == NULL) return;
    xlink::HandleELink effect;
    xlink::UserInstanceELink::searchAndEmit(&effect, events.mEffects, name);
}

static Rail* getRail(u8 index)
{
    if (!sMapMgr->hasRails()) return NULL;
    return ((sead::PtrArray<Rail>*)sMapMgr->getRails())->at(index);
}

static RailPoint* getFirstPoint(Rail* rail)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(0) : NULL;
}

static void jumpLightsTo(sead::Vector3f position)
{
    const sead::PtrArray<LightTransition>& transitions = (const sead::PtrArray<LightTransition>&)sLightMgr->mTransitions;
    for (s32 i = 0; i < transitions.size(); i++) {
        LightTransition* transition = transitions.at(i);
        if (transition->mDarkLights != NULL) transition->mDarkLights->jumpTo(&position);
        if (transition->mPlayerLights != NULL) transition->mPlayerLights->jumpTo(&position);
    }
}

void PlayerStateDemo::enter(PlayerStateChange* change)
{
    const PlayerDemoArg* arg = (const PlayerDemoArg*)change->mArg;

    mModel->mTiltRate = 1.0f;
    switch (change->mState) {
    case cPlayerState_OneAnm: {
        mTargetAngle = *mAngle;
        if (change->mPrevState == cPlayerState_DemoNoMainGame) mPlayer->setHidden(false);
        PlayerAnimId anim = arg->mAnim;
        switch (anim) {
        case cPlayerAnim_Wait:
            playAnim(mModel, anim, true, 25);
            mAnimEnd = cDemoAnimEnd_Stay;
            if (arg->mHoldsSword) mStateMgr->holdSword();
            break;
        case cPlayerAnim_DieEd:
            playAnim(mModel, anim, false, 6);
            mAnimEnd = cDemoAnimEnd_StayDown;
            mMover->mIsBodyCheckEnabled = false;
            break;
        case cPlayerAnim_ItemGetB:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Stay;
            mModel->setFace(1);
            sSoundMgr->playSystemSE("SE_PL_EVENT_TRIFORCE_UP", NULL);
            if (arg->mHoldsSword) mStateMgr->holdSword();
            mTargetAngle = *mAngle + 0x80000000;
            break;
        case cPlayerAnim_WaitTelepathy:
            if ((mMover->mGround.mCodes & 0x80) && mMover->mGround.mMaterial == cMaterial_Water) {
                playAnim(mModel, cPlayerAnim_SwimWait, true, 24);
                mAnimEnd = cDemoAnimEnd_Stay;
            } else {
                playAnim(mModel, anim, true, 24);
                mAnimEnd = cDemoAnimEnd_Leave;
            }
            if (arg->mHoldsSword) mStateMgr->holdSword();
            mModel->mTiltRate = 0.0f;
            break;
        case cPlayerAnim_Dance: {
            sSoundMgr->playSystemSE("SE_PL_EVENT_SWORD_UP", NULL);
            mModel->setFace(3);
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Leave;
            if (arg->mHoldsSword) mStateMgr->holdSword();
            sead::Vector3f throwSpeed = { 0.0f, 0.0f, 0.0f };
            mPlayer->throwCarried(&throwSpeed, 1);
            break;
        }
        case cPlayerAnim_TurnBack:
            playAnim(mModel, anim, false, 6);
            mAnimEnd = cDemoAnimEnd_Leave;
            if (*mCarriedId != 0) mModel->mUpperAnim.play(cPlayerAnim_GrabWait, true, true, 6);
            break;
        case cPlayerAnim_Skyward:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Stay;
            mModel->setFace(3);
            sSoundMgr->playSystemSE("SE_PL_EVENT_SWORD_UP_AFTER_TRIFORCE", NULL);
            sSoundMgr->stopBgm(15);
            if (arg->mHoldsSword) mStateMgr->holdSword();
            emitEffect(mPlayer->mEventPlayer, "TriForceGet");
            emitEffect(mPlayer->mEventPlayer, "TriForceGetPose");
            break;
        case cPlayerAnim_WaitCross:
        case cPlayerAnim_WaitCrossS:
        case cPlayerAnim_WaitTriForce:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Stay;
            if (arg->mHoldsSword) mStateMgr->holdSword();
            break;
        case cPlayerAnim_MSdraw:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_PlayNext;
            mNextAnim = cPlayerAnim_MSdrawWait;
            if (arg->mHoldsSword) mStateMgr->holdSword();
            break;
        case cPlayerAnim_MSreplace:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Leave;
            break;
        case cPlayerAnim_MMabsorb:
            playAnim(mModel, anim, true, 6);
            mAnimEnd = cDemoAnimEnd_Leave;
            mMover->mIsBodyCheckEnabled = false;
            mPlayer->mIsCollisionOff = true;
            break;
        }
        break;
    }

    case cPlayerState_RailWalk:
        mRail = getRail(arg->mRail);
        mIsRailReversed = arg->mIsRailReversed;
        if (mRail != NULL) {
            mRailStart = getFirstPoint(mRail)->mPosition;
            mRailLength = calcRailLength(mRail);
        }
        mRailStep = cRailWalkStep_ToStart;
        mRailFrame = 0;
        break;

    case cPlayerState_Pullup:
        mActorId = arg->mActorId;
        break;

    case cPlayerState_TakeAlong:
        mActorId = arg->mActorId;
        mMovesToTarget = false;
        break;

    case cPlayerState_TakeAlongBandolero: {
        mActorId = arg->mActorId;
        mMovesToTarget = false;
        InteractActor* actor = sead::DynamicCast<InteractActor>(sActorMgr->mTable.findById(arg->mActorId));
        if (actor != NULL) {
            sead::Vector3f toActor;
            toActor.setSub(actor->mPosition, *mPosition);
            mTargetAngle = angleOf(toActor) + 0x80000000;
        }
        break;
    }

    case cPlayerState_WarpHoleOut: {
        mIsStageChangeWanted = false;
        mActorId = arg->mActorId;
        mTargetPosition = *mPosition;
        Actor* actor = sead::DynamicCast<Actor>(sActorMgr->mTable.findById(mActorId));
        if (actor != NULL) mTargetPosition = actor->mPosition;
        mTargetPosition.z += 0.15f;
        mVelocity->x = 0.0f;
        mVelocity->y = 0.0f;
        mVelocity->z = 0.0f;
        mTimer = 0;
        mPlayer->setGlowEnabled(true);
        mPlayer->restoreColor(1);
        WarpHoleBase* warpHole = sead::DynamicCast<WarpHoleBase>(sActorMgr->mTable.findById(mActorId));
        if (warpHole != NULL) warpHole->onPlayerLand();
        MojWarpSages* sagesWarp = sead::DynamicCast<MojWarpSages>(sActorMgr->mTable.findById(mActorId));
        mIsSageWarp = sagesWarp != NULL;
        mIsLongFade = false;
        if (sagesWarp != NULL) mIsLongFade = sagesWarp->unk478 == 1;
        mIsWarpHoleWaitWanted = true;
        break;
    }

    case cPlayerState_WarpHoleIn:
    case cPlayerState_WarpSagesIn:
        mPosition->z += 0.15f;
        sSoundMgr->enableAllSounds();
        mPlayer->setGlowEnabled(true);
        break;

    case cPlayerState_WarpFloorOut: {
        mVelocity->x = 0.0f;
        mVelocity->y = 0.0f;
        mVelocity->z = 0.0f;
        mActorId = arg->mActorId;
        mAnimSpeed = mModel->mUpperAnim.getSpeed();
        mTimer = 0;
        mPlayer->setGlowEnabled(true);
        mPlayer->restoreColor(1);
        mWarpsInStage = arg->mWarpsInStage;
        if (mWarpsInStage) mFade.mDestination = arg->mDestination;
        AreaWarpTile* tile = sead::DynamicCast<AreaWarpTile>(sActorMgr->mTable.findById(mActorId));
        if (tile != NULL) tile->playGoEvent();
        mIsWarpFloorWaitWanted = true;
        break;
    }

    case cPlayerState_WarpFloorIn: {
        mTimer = 0;
        mPlayer->mIsVisible = true;
        *mAngle = mStartAngle;
        sead::Vector3f halfOffset;
        halfOffset.setMul(mWarpOffset, 0.5f);
        mPosition->setSub(*mPosition, halfOffset);
        sSoundMgr->enableAllSounds();
        break;
    }

    case cPlayerState_WarpSagesOut:
        mIsStageChangeWanted = false;
        mActorId = 0;
        mPosition->z += 0.15f;
        mVelocity->x = 0.0f;
        mVelocity->y = 0.0f;
        mVelocity->z = 0.0f;
        mTimer = 0;
        mPlayer->setGlowEnabled(true);
        mPlayer->restoreColor(1);
        sSoundMgr->playSE("SE_S_WARP_HOLE_SAGE_IN", NULL);
        break;

    case cPlayerState_BroomRide:
        mBroomPosition = *mPosition;
        mActorId = arg->mActorId;
        mPositionSpring.mValue = *mPosition;
        mModel->setFace(0);
        mVelocity->x = 0.0f;
        mVelocity->y = 0.0f;
        mVelocity->z = 0.0f;
        break;

    case cPlayerState_BroomTransferIn: {
        mBroomPosition = *mPosition;
        mActorId = arg->mActorId;
        sead::Vector3f up;
        sead::Vector3f lightPosition;
        up.setMul(sead::Vector3f::ey, 25.0f);
        lightPosition.setAdd(mPlayer->mPosition, up);
        jumpLightsTo(lightPosition);
        if (mStateMgr->mRoomChangeEvent != NULL) mStateMgr->mRoomChangeEvent->finish(true);
        break;
    }

    case cPlayerState_BroomLandA:
        mHasLanded = false;
        break;

    case cPlayerState_CrossResult:
        mResultAnim = arg->mAnim;
        playAnim(mModel, mResultAnim, true, 6);
        mAnimEnd = cDemoAnimEnd_Leave;
        if (mResultAnim == cPlayerAnim_Skyward) {
            sSoundMgr->playSystemSE("SE_PL_EVENT_CROSS_SWORD_UP", NULL);
            mModel->setFace(3);
        } else if (mResultAnim == cPlayerAnim_Dejected) {
            mModel->setFace(4);
            mStateMgr->clearHeldItem();
        } else if (mResultAnim == cPlayerAnim_Sad) {
            mModel->setFace(5);
            mStateMgr->clearHeldItem();
        }
        break;

    case cPlayerState_DemoWalkToTarget:
        mHasArrived = false;
        mTargetPosition = arg->mTargetPosition;
        mTargetAngle = arg->mTargetAngle;
        mArrivalTimer = -1;
        break;

    case cPlayerState_DemoNoMainGame:
        mPlayer->setHidden(true);
        break;
    }
}
