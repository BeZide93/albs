static CollisionShape* createSphere()
{
    s32 type = cCollisionShapeType_Sphere;
    return createCollisionShape(&type);
}

static void setSphere(CollisionShape* shape, const sead::Vector3f& position, f32 radius)
{
    shape->mPosition = position;
    ((CollisionShapeSphere*)shape)->mRadius = radius;
}

EnemySoldier::EnemySoldier(ActorParam* param)
    : EnemySoldierStateBase(param, 12, this),
      mWeapon(NULL),
      mShield(NULL),
      mWeaponCollider(NULL),
      mWeaponShape(NULL),
      mGuardShape(NULL),
      mShieldShape(NULL),
      mSpeeds(NULL),
      mWeaponHitAttr(NULL),
      mShieldHitAttr(NULL),
      mBodyHitDelegate(this, &EnemySoldier::onHit),
      mWeaponDelegate(this, &EnemySoldier::onWeaponContact),
      mSwordDelegate(this, &EnemySoldier::onSwordContact),
      mShieldDelegate(this, &EnemySoldier::onShieldContact),
      mShieldFilterDelegate(this, &EnemySoldier::filterShieldContact),
      mShieldHit(new HitInfo()),
      mShieldHookShotId(0),
      mLostFrames(0),
      mAvoidSide(0),
      mTilt(0),
      mWallAngle(0),
      mIsDashAnim(false),
      mIsShieldChecked(false),
      mHasGuarded(false),
      mIsShieldHit(false),
      mHasShield(false)
{
    mWeaponOffset.x = 0.0f;
    mWeaponOffset.y = 0.0f;
    mWeaponOffset.z = 0.0f;

    sead::FixedSafeString<24> shieldName;
    sead::FixedSafeString<24> modelName;
    sead::FixedSafeString<24> weaponName;
    copyText_00689894(&shieldName, "Heishi_shield", -1);
    copyText_00689894(&modelName, "Heishi", -1);
    s32 id = getActorId();
    s32 animNum = 15;
    s32 kind;    // of the speeds
    mAppearAnim = 14;
    if (id == cActorId_EnemySoldierDagger) {
        copyText_00689894(&weaponName, "Heishi_dagger", -1);
        kind = 2;
    } else if (id == cActorId_EnemyTarosBlue || id == cActorId_EnemyTarosRed) {
        mAppearAnim = -1;
        animNum = 14;
        copyText_00689894(&modelName, "Taros", -1);
        if (id == cActorId_EnemyTarosBlue) {
            copyText_00689894(&weaponName, "Taros_spear00", -1);
            kind = 7;
        } else {
            copyText_00689894(&weaponName, "Taros_spear01", -1);
            kind = 8;
        }
    } else if (id == cActorId_EnemyMoriblinSword || id == cActorId_EnemyMoriblinSpear) {
        mAppearAnim = -1;
        copyText_00689894(&modelName, "Moriblin", -1);
        copyText_00689894(&shieldName, "Moriblin_shield", -1);
        if (id == cActorId_EnemyMoriblinSword) {
            copyText_00689894(&weaponName, "Moriblin_sword", -1);
            kind = 5;
        } else {
            copyText_00689894(&weaponName, "Moriblin_spear", -1);
            kind = 6;
        }
    } else if (id == cActorId_EnemySoldierGreat) {
        mAppearAnim = -1;
        copyText_00689894(&modelName, "Heishi_great", -1);
        copyText_00689894(&shieldName, "Heishi_great_shield", -1);
        copyText_00689894(&weaponName, "Heishi_great_sword", -1);
        kind = 9;
        mModelScale.x = 1.085f;
        mModelScale.y = 1.085f;
        mModelScale.z = 1.085f;
        mNoticeDistance = 5.0f;
    } else if (id == cActorId_EnemySoldierGreenSpear || id == cActorId_EnemySoldierRedSpear) {
        copyText_00689894(&weaponName, "Heishi_spear", -1);
        kind = id == cActorId_EnemySoldierGreenSpear ? 3 : 4;
    } else {
        copyText_00689894(&weaponName, "Heishi_sword", -1);
        kind = id == cActorId_EnemySoldierBlue ? 1 : 0;
    }

    createEnemySoldierAnims(this, animNum);
    if (kind == 5 || kind == 6) {
        addAnim(14, "guard_shield00");
        bindAnim(14, mModel);
    } else if (kind < 5) {
        addAnim(14, "kusa_appear00");
        bindAnim(14, mModel);
    }
    addAnim(13, "guard00");
    bindAnim(13, mModel);
    startAnim();
    mSpeeds = &sEnemySoldierSpeeds[kind];
    mWeaponOffset = mSpeeds->mWeaponOffset;
    mSpeed = mSpeeds->mWalkSpeed;

    ModelResource* resource = mProfile->findModelResource_00527934(modelName.cstr());
    s32 modelIndex = resource->findModelIndex(weaponName);
    mWeapon = new EnemyJointModel(this, "Rhand", 0, modelIndex, NULL, 0, NULL, 0, 11);
    if (mWeapon == NULL || mWeapon->mModel == NULL) {
        mIsDead = true;
        return;
    }
    mWeapon->mModel->mTiltBackRate = 0.0f;
    if (id != cActorId_EnemySoldierDagger && id != cActorId_EnemyTarosBlue && id != cActorId_EnemyTarosRed) {
        modelIndex = resource->findModelIndex(shieldName.cstr());
        mShield = new EnemyJointModel(this, "Lhand", 0, modelIndex, NULL, 0, NULL, 0, 11);
        if (mShield == NULL || mShield->mModel == NULL) {
            mIsDead = true;
            return;
        }
        mShield->mModel->mTiltBackRate = 0.0f;
    }
    (void (EnemySoldier::*&)())mOnFound = &EnemySoldier::onFound;
    (void (EnemySoldier::*&)())mOnReactionEnd = &EnemySoldier::onReactionEnd;

    mWeaponShape = mGuardShape = createSphere();
    mWeaponCollider = new Collider();
    mWeaponHitAttr = getHitAttr(1);
    mWeaponCollider->mAttr.unk12 &= ~0xC;
    setSphere(mWeaponShape, mSpeeds->mWeaponOffset, 0.25f);
    mWeaponShape->update();
    setSphere(mGuardShape, mSpeeds->mWeaponOffset, 0.25f);
    mGuardShape->mFlags |= 1;
    mGuardShape->mAttribute = 0xE0;
    mGuardShape->update();
    if (kind == 5 || kind == 6) {
        mShieldHitAttr = getHitAttr(2);
        mShieldShape = createSphere();
        setSphere(mShieldShape, sEnemySoldierShieldOffset, 0.6f);
        mShieldShape->mAttribute = 0xE0;
        mShieldShape->mFlags |= 1;
        mShieldShape->update();
        mHitCallback = (EnemyBaseDelegate*)&mBodyHitDelegate;
        mHasShield = true;
    }
    s32 ownerId = mId;
    initCollider(mWeaponCollider, mWeaponShape, mWeaponHitAttr, &ownerId, mRoom, (ContactDelegate*)&mWeaponDelegate, 0xFFF3);
    mWeaponShape->mFlags |= 8;
    mParts.addBody(mWeaponCollider);
    mEnemyFlags &= ~8;

    if (id == cActorId_EnemySoldierBlue || id == cActorId_EnemyTarosRed || id == cActorId_EnemyMoriblinSpear) {
        setMaterialAnimFrame(1.0f);
    } else if (id == cActorId_EnemySoldierRedSpear) {
        setMaterialAnimFrame(2.0f);
    } else {
        setMaterialAnimFrame(0.0f);
    }
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);

    mStateMachine.registerState(9, "cState_Charge", &EnemySoldier::enterCharge, &EnemySoldier::executeCharge, &EnemySoldier::exitCharge);
    mStateMachine.registerState(10, "cState_AvoidWall", &EnemySoldier::enterAvoidWall, &EnemySoldier::executeAvoidWall, &EnemySoldier::exitAvoidWall);
    mStateMachine.registerState(11, "cState_ShieldHook", &EnemySoldier::enterShieldHook, &EnemySoldier::executeShieldHook, &EnemySoldier::exitShieldHook);
    if (param->mArgs[2] == 1 || param->mArgs[2] == 3) {
        mStateMachine.change(cSoldierBaseState_Appear);
    } else if (param->mArgs[2] == 2) {
        mStateMachine.change(cSoldierBaseState_GrassAppear);
    } else {
        mStateMachine.change(cSoldierBaseState_Walk);
    }
    updateModel(NULL, 0);
    if (mWeapon != NULL) mWeapon->update(NULL, NULL, NULL);
    if (mShield != NULL) mShield->update(NULL, NULL, NULL);
}
