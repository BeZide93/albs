
static f32 clamp(f32 value, f32 min, f32 max)
{
    if (value < min) return min;
    return value > max ? max : value;
}

static void setFrame(AnimTrack* track, f32 frame)
{
    if (track->mFrame == frame) return;
    track->mFrame = frame;
    track->mIsFrameSet = true;
}

static bool hasGameTalk(Course course)
{
    return (u32)course <= cCourse_EnemyAttackL && course != cCourse_Dummy7;
}

Kokko::Kokko(ActorParam* param)
    : CarryObject(param, true),
      mGuardContact(new GuardContact()),
      mHitInfo(new HitInfo()),
      mOwnContactDelegate(this, &Kokko::onContact),
      mHitDelegate(this, &Kokko::onHit),
      mPushFilter(this, &Kokko::filterPush),
      mGuardDelegate(NULL, NULL),
      mColorAnimator(NULL),
      mShape(NULL),
      mCollider(new Collider()),
      unk578(0xF),
      unk579(-1),
      unk57A(-1),
      unk588(0),
      unk58A(1),
      unk58C(1.0f),
      mPitch(0),
      mTargetAngle(0),
      mFleeAngle(0),
      mSwayTime(0),
      mTurnWait(0),
      mSpeed(0.0f),
      mGroundHeight(param->mPosition.y),
      mLiftScale(1.0f),
      mFallScale(1.0f),
      mAngryTimer(0),
      mDamageNum(0),
      mLevel(0),
      mGameStep(0),
      mIsFlashing(false),
      mIsFleeAngleNew(false),
      mCanSwarm(param->mFlagNums[0] != 0),
      mIsAttackPhase2(false),
      mHasHitWall(false),
      mIsWingSoundPlayed(false),
      mAttackerKind(0),
      mTalkEvent(NULL),
      mTalker(NULL),
      mActionDelegate(NULL, NULL),
      mBranchDelegate(NULL, NULL),
      mRecordSeconds(0),
      mTalkRequest(-1),
      mHasGameTalk(true),
      mHasNoRecord(false),
      mTouchesPit(false)
{

    mKind = (KokkoKind)(u32)clamp((f32)(u8)param->mArgs[1], 0.0f, 4.0f);
    if (getActorId() == cActorId_ObjHonekko) {
        mKind = cKokkoKind_Honekko;
    } else if (getActorId() == cActorId_ObjKokkoMiniGame) {
        mKind = cKokkoKind_MiniGame;
    }

    if (mKind == cKokkoKind_MiniGame) {
        sPlayerMgr->setLowLifeSoundOff(true);
        sMenuMgr->closeMainGameScene();
        sMenuMgr->mFlags |= 1;
        mLevel = (u32)clamp((f32)param->mArgs[0], 0.0f, 3.0f);

        mStateMachine.initialize(this, 12);
        mEventPlayer.mStateMachine = &mStateMachine;
        mEventPlayer.mStateNum = 12;
        mStateMachine.registerState(9, "cState_GameWait", &Kokko::enterGameWait, &Kokko::executeGameWait, NULL);
        mStateMachine.registerState(10, "cState_MiniGame", &Kokko::enterMiniGame, &Kokko::executeMiniGame, NULL);
        mStateMachine.registerState(11, "cState_Flow", &Kokko::enterFlow, &Kokko::executeFlow, NULL);
        mCalcsOutOfRange = true;
        mViewDistanceSq = -1.0f;
        mHasGameTalk = hasGameTalk(sStageMgr->mLocation.mCourse);
        mHasNoRecord = !sMiniGameMgr->hasRecord(0);

        mTalkEvent = new TalkEvent();
        mActionDelegate = KokkoActionDelegate(this, &Kokko::updateAction);
        mTalkEvent->mFlowPlayer.mEventHandler = &mActionDelegate;
        mBranchDelegate = KokkoBranchDelegate(this, &Kokko::evaluateBranch);
        mTalkEvent->mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
        registerEventReceiver();
        mTalker = new KokkoTalker(this);
        mStateMachine.change(11);
        return;
    }

    mShadow = createShadow(0);
    mAttackerKind = (u32)clamp((f32)(u8)param->mArgs[2], 0.0f, 3.0f);
    bool isHarmless = false;
    if (mAttackerKind == 2 || mAttackerKind == 3) {
        isHarmless = true;
        if (mAttackerKind == 3) {
            sead::Vector3f scale;
            scale.x = 1.0f;
            scale.y = 4.0f;
            scale.z = 1.0f;
            mShadow->setScale(&scale);
            mKind = cKokkoKind_Falling;
        }
        mAttackerKind = 1;
    }

    mKokkoModel = createModel(1, 0, 0, true, 0, 0);
    for (s32 i = 0; i < mKokkoModel->mMaterialStates->mNum; i++) {
        H3dMaterialState* state = &mKokkoModel->mMaterialStates->mStates[i];
        if (state != NULL) state->mFlags |= 0x400;
    }
    mTouchPosition = mPosition;
    mModel = mKokkoModel;

    ModelResource* resource = mProfile->mModelResources[0];
    if (mKind == cKokkoKind_Big) {
        mAnimator = createAnimator(1, true);
        mAnimator->loadResource_00169688(0, "fly", resource);
        mAnimator->createBuffers(-1, -1, NULL);
    } else {
        mAnimator = createAnimator(9, true);
        for (s32 i = 0; i < 9; i++) mAnimator->loadResource_00169688(i, sObjKokkoAnimNames[i], resource);
        mAnimator->createBuffers(-1, -1, NULL);
        mAngle = (s32)((sGlobalRandom->getF32() * 360.0f - 180.0f) * 11930464.0f);
    }
    AnimRequest request(0, 0, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->apply(mKokkoModel, 0);

    if (mKind == cKokkoKind_Falling) {
        mColorAnimator = new Animator(1, sEmptyString, 1);
        mColorAnimator->loadResource(0, "color", mProfile->mModelResources[0]);
        mColorAnimator->bind(0, mKokkoModel);
        mColorAnimator->createBuffers(-1, -1, NULL);
        AnimRequest colorRequest(0, 10, false);
        mColorAnimator->play(&colorRequest);
        setFrame(mColorAnimator->mTracks, 1.0f);
        mColorAnimator->mTracks->mSpeed = 0.0f;
        mColorAnimator->update();
        mColorAnimator->apply(mKokkoModel, 0);
    }

    mShadow->setVisible(true);
    if (mAttackerKind == 1) {
        Actor* parent = sActorMgr->mTable.findById(mParentId);
        if (parent == NULL) {
            mIsDead = true;
            return;
        }
        s32 shapeIndex = 0;
        Kokko* game = sead::DynamicCast<Kokko>(parent);
        if (game != NULL && game->mKind == cKokkoKind_MiniGame) {
            mLevel = game->mLevel + 1 > 4 ? 4 : game->mLevel + 1;
            if (mLevel == 4) mGameStep = (u32)clamp((f32)param->mArgs[3], 0.0f, 9.0f);
            if (mKind != cKokkoKind_Big) shapeIndex = 1;
        }
        mShape = createShape(shapeIndex);
        mShape->mPosition = mPosition;
        mShape->update();
        mCalcsOutOfRange = true;
        mViewDistanceSq = -1.0f;
    } else {
        createInteractShape(0);
        mShape = mInteractShape;
        mInteractCollider.unk3C = 0.8f;
        registerInteractCollider();
    }
    updateModel();

    mOwnContactDelegate = KokkoContactDelegate(this, &Kokko::onContact);
    mContactDelegate = (ContactDelegate*)&mOwnContactDelegate;
    mHitDelegate = KokkoContactDelegate(this, &Kokko::onHit);
    mPushFilter = KokkoContactDelegate(this, &Kokko::filterPush);
    mGuardDelegate = KokkoContactDelegate(this, &Kokko::onGuardContact);
    mCollider->unk3C = 0.8f;
    s32 ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mGuardDelegate, 0xF7FF);

    mStateMachine.initialize(this, 12);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 12;
    mStateMachine.registerState(0, "cState_Wait", &Kokko::enterWait, &Kokko::executeWait, NULL);
    mStateMachine.registerState(1, "cState_Move", &Kokko::enterMove, &Kokko::executeMove, NULL);
    mStateMachine.registerState(2, "cState_Run", &Kokko::enterRun, &Kokko::executeRun, NULL);
    mStateMachine.registerState(3, "cState_Reaction", &Kokko::enterReaction, &Kokko::executeReaction, NULL);
    mStateMachine.registerState(4, "cState_Fall", &Kokko::enterFall, &Kokko::executeFall, NULL);
    mStateMachine.registerState(5, "cState_Lifted", &Kokko::enterLifted, &Kokko::executeLifted, NULL);
    mStateMachine.registerState(6, "cState_Thrown", &Kokko::enterThrown, &Kokko::executeThrown, NULL);
    mStateMachine.registerState(7, "cState_FlyAttack", &Kokko::enterFlyAttack, &Kokko::executeFlyAttack, NULL);
    mStateMachine.registerState(8, "cState_GndAttack", &Kokko::enterGndAttack, &Kokko::executeGndAttack, NULL);
    if (isHarmless) mCollider->mAttr.mDamage = 0;

    if (mKind != cKokkoKind_Big && mAttackerKind != 1) {
        if (mCollider != NULL) setHitAttr(mCollider);
        mStateMachine.change(sGlobalRandom->getU32(100) < 50 ? 0 : 1);
        return;
    }
    if (mKind == cKokkoKind_Falling && mCollider != NULL) setHitAttr(mCollider);
    mStateMachine.change(7);
}
