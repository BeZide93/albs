// How far it leans at this angle.
static f32 getLean(f32 rate, s32 angle)
{
    f32 distance = (f32)angle;
    if (!(distance > 0.0f)) distance = -distance;
    return (0.0f - rate) * (distance - 0.0f) / 2147483648.0f + rate;
}

static f32 sinOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[0] + entry[1] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

static void initQuery(HitQuery* query)
{
    query->mCorrection = NULL;
    query->mFilterDelegate = NULL;
    query->mRoom = -1;
    query->mOwnerId = 0;
    query->mCodeMask = 0xFF;
    query->mHitAttr = NULL;
    query->mShape = NULL;
    query->unk20 = 0;
}

void EnemySoldier::calc()
{
    mIsShieldChecked = false;
    if (mIsUpdated) {
        const f32 degrees30 = 357913952.0f;
        f32 tiltFrontRate = mModel->mTiltFrontRate;
        f32 lean = getLean(mModel->mTiltBackRate, mAngle);
        if (mAngle >= 0) {
            mTilt = (s32)(lean * degrees30 * tiltFrontRate);
        } else {
            mTilt = (s32)(lean * degrees30 * lean * lean * tiltFrontRate);
        }
    }
    EnemySoldierStateBase::calc();
    mShieldHit->clear();
    if (!mIsUpdated) return;

    bool isHit = false;
    if (mWeapon != NULL) {
        mWeapon->update(NULL, NULL, NULL);
        if (mStateMachine.mState == 9 || mStateMachine.mState == 10) {        // it charges or goes around a wall
            sead::Vector3f position = mWeaponOffset;
            rotateY(&position, mAngle);
            position.z -= sinOf(mTilt) * 0.8f;
            position.setAdd(position, mPosition);
            mGuardShape->mPosition = position;
            mGuardShape->update();

            HitQuery query;
            initQuery(&query);
            query.mContactDelegate = (ContactDelegate*)&mSwordDelegate;
            query.mShape = mGuardShape;
            query.mOwnerId = mId;
            query.mCodeMask = 1;
            mShieldHitKind = 0x1F;
            if (getActorId() != cActorId_EnemySoldierDagger && sCollisionMgr->checkHitInRoom(&query, 0x200)) {
                isHit = true;
                mHasGuarded = true;
                if (mShieldHitAttr != NULL) {
                    startReaction(cRT_SmallKnockBack);
                } else {
                    startReaction(cRT_AttackBack);
                }
            }
        }
    }
    if (mShield != NULL) mShield->update(NULL, NULL, NULL);
    if (!mIsShieldChecked && !isHit && checkShieldHit()) {
        mHasGuarded = true;
        startReaction(cRT_SmallKnockBack);
    }
}
