void EnemyHagureBoss::calc()
{
    s32 bc0[35];
    s32 v;
    s32 pulseKind;
    Shadow* swordShadow2;
    f32 x;
    setEffectHeight(2.5f);
    s32 startLife = mStartLife;
    s16 life = mLife;
    if (!((f32)startLife * 0.19999999f >= (f32)life)) {
        if (!((f32)startLife * 0.39999998f >= (f32)life)) goto L24;
        pulseKind = 1;
        if (life > 0) goto L23;
    } else {
        pulseKind = 2;
        if (life > 0) goto L23;
    }
    pulseKind = 0;
L23:;
    mPulseKind = pulseKind;
L24:;
    mShieldCollider->mIsEnabled = false;
    u16 guardFrames = mGuardFrames;
    if (guardFrames != 0) mGuardFrames = guardFrames - 1;
    u16 v3 = field<u16>(this, 0xB52);
    if (v3 != 0) field<u16>(this, 0xB52) = v3 - 1;
    bool isActive = updateDamage();
    if (!isActive) return;
    s8 state = mStateMachine.mState;
    if (state != 16 && state != 0x12 && state != 4 && state != 0xE && state != 0xF && state != 5 && (mPhase >= 3 || (state != 6 && mHitCounter.mDuration > mHitCounter.mTime)) && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    mShakeOffset = *&sead::Vector3f::zero;
    f32 shakeAmplitude = mShakeAmplitude;
    if (shakeAmplitude != 0.0f) {
        mShakeAmplitude = shakeAmplitude + -shakeAmplitude * 0.2f;
        s32 newShakePhase = sEnemyHagureBossShakeStep + mShakePhase;
        mShakePhase = newShakePhase;
        s32 shakeAngle = newShakePhase * sEnemyHagureBossShakeRate;
        f32* sinCos = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
        mShakeOffset.x = (*sinCos + sinCos[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * mShakeAmplitude;
        rotateY(&mShakeOffset, mAngle);
    }
    if (!mHasLostShield) {
        f32 armShakeAmplitude = mArmShakeAmplitude;
        mJointCallback.mOffset = 0.0f;
        if (armShakeAmplitude != 0.0f) {
            mArmShakeAmplitude = armShakeAmplitude + -armShakeAmplitude * 0.2f;
            s32 newArmShakePhase = sEnemyHagureBossArmShakeStep + mArmShakePhase;
            mArmShakePhase = newArmShakePhase;
            s32 armShakeAngle = newArmShakePhase * sEnemyHagureBossArmShakeRate;
            f32* armSinCos = &sSinCosTable[((u32)armShakeAngle >> 0x18) * 4];
            mJointCallback.mOffset = (*armSinCos + armSinCos[1] * ((f32)(u32)(armShakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * mArmShakeAmplitude;
        }
    }
    if ((u8)mStateMachine.mState != cState_DosunWait) {
        applyGravity(&mVelocity.y, true, getGravity());
        stopFall(&mVelocity.y);
    }
    mModel->mAlpha = mAlpha;
    f32 x20 = mAlpha;
    f32 bodyShadowScale = mBodyShadowScale;
    mBodyShadowScale = bodyShadowScale + (x20 < 0.45f ? -bodyShadowScale : 1.0f - bodyShadowScale) * 0.3f;
    mShadowScale = mBodyShadowScale;
    mHitSide = cHagureBossHitSide_None;
    move();
    updateCollision();
    s8 state2 = mStateMachine.mState;
    if (state2 != 0 && state2 != 16 && state2 != 0x12) {
        field<s32>(bc0, 0x0) = 0;
        field<s32>(bc0, 0x4) = 0;
        checkHitInRoom(mSwordHitShape, (ContactDelegate*)mSwordHitDelegate, mBodyMask, (ContactDelegate*)field<s32>(bc0, 0x0), (HitAttr*)field<s32>(bc0, 0x4));
    }
    if (!mHasLostShield) {
        s8 state3 = mStateMachine.mState;
        if (state3 != 16 && state3 != 0) {
            field<s32>(bc0, 0x0) = 0;
            field<s32>(bc0, 0x4) = 0;
            checkHitInRoom(mShieldHitShape, (ContactDelegate*)mShieldHitDelegate, mBodyMask, (ContactDelegate*)field<s32>(bc0, 0x0), (HitAttr*)field<s32>(bc0, 0x4));
        }
    }
    updateModel(NULL, 0);
    bool isShadowShown = isShadowVisible();
    if (isShadowShown) {
        ((sead::Vector3f*)bc0)->setSub(mSwordTip, mSwordBase);
        field<s32>(bc0, 0x48) = (s32)bc0 + 0x24;
        s32 swordAngle = angleOf(*(sead::Vector3f*)bc0);
        makeRotationXYZ((sead::Matrix33f*)field<s32>(bc0, 0x48), 0, swordAngle, 0);
        ((sead::Vector3f*)bc0)->setMul(*(sead::Vector3f*)bc0, 0.5f);
        ((sead::Vector3f*)bc0)->setAdd(*(sead::Vector3f*)bc0, mSwordBase);
        copy<3>(&mSwordShadowPosition, bc0);
        mSwordShadow->setPosition(&mSwordShadowPosition);
        if ((u8)mStateMachine.mState == cState_DosunWait) {
            s32 x63 = bits(sEnemyHagureBossSwordShadowScale.x);
            HitAttr* hitAttr = data_0073CFE8;
            field<s32>(bc0, 0x8) = data_0073CFEC;
            field<s32>(bc0, 0x0) = x63;
            field<s32>(bc0, 0x4) = (s32)hitAttr;
            ((sead::Vector3f*)bc0)->setMul(*(sead::Vector3f*)bc0, mAlpha);
            Shadow* swordShadow = mSwordShadow;
            swordShadow2 = swordShadow;
            swordShadow->mScale.x = field<f32>(bc0, 0x0);
            swordShadow->mScale.y = field<f32>(bc0, 0x4);
            swordShadow->mScale.z = field<f32>(bc0, 0x8);
        } else {
            swordShadow2 = mSwordShadow;
            swordShadow2->mScale.x = sEnemyHagureBossSwordShadowScale.x;
            swordShadow2->mScale.y = flt((s32)data_0073CFE8);
            swordShadow2->mScale.z = flt(data_0073CFEC);
        }
        swordShadow2->updateScale2();
        mSwordShadow->setRotation((sead::Matrix33f*)((s32)bc0 + 0x24));
    }
    s32 spinAngle = mSpinAngle;
    field<s32>(bc0, 0x8) = 0;
    field<s32>(bc0, 0xC) = spinAngle;
    field<s32>(bc0, 0x10) = 0;
    makeMatrixZXY((sead::Matrix34f*)((s32)bc0 + 0x28), (s32*)((s32)bc0 + 8), &mShakeOffset);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    multiplyMatrix(&model->mMatrix, &mModel->mMatrix, (sead::Matrix34f*)((s32)bc0 + 0x28));
    mModel->updateMatrix();
    ActorModel* model2 = mModel;
    new ((void*)((s32)bc0 + 32)) sead::SafeString("head");
    s32 headJoint = mModel->findJoint("head");
    nn::math::MTX34Copy((sead::Matrix34f*)((s32)bc0 + 0x58), &model2->mSkeletonState->mMatrices[headJoint]);
    mHeadPosition.x = field<f32>(bc0, 0x64);
    mHeadPosition.y = field<f32>(bc0, 0x74);
    mHeadPosition.z = field<f32>(bc0, 0x84);
    updateWeapons();
    updateShield();
    if (mBreathesFire) {
        ActorModel* model3 = mModel;
        s32 mouthJoint = mModel->findJoint("mouth");
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)bc0 + 32), &model3->mSkeletonState->mMatrices[mouthJoint]);
        field<s32>(bc0, 0x10) = field<s32>(bc0, 0x2C);
        field<s32>(bc0, 0x14) = field<s32>(bc0, 0x3C);
        field<s32>(bc0, 0x18) = field<s32>(bc0, 0x4C);
        s32 id = mId;
        field<s32>(bc0, 0x4) = 1;
        field<s32>(bc0, 0x54) = id;
        field<s32>(bc0, 0x0) = 2;
        ObjLynelFire::create((sead::Vector3f*)((s32)bc0 + 16), mAngle, (s32*)((s32)bc0 + 0x54), sEnemyHagureBossFirePitch, field<s32>(bc0, 0x0), field<s32>(bc0, 0x4));
        mBreathesFire = false;
    }
    GuardContact* swordContact = mSwordContact;
    swordContact->mActorId = 0;
    swordContact->mDepth = -3.40282347e38f;
    updateFires();
}
