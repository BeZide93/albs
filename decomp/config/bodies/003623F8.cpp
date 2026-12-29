static inline sead::Vector3f above(const sead::Vector3f& position, f32 height)
{
    sead::Vector3f result;
    result.x = position.x;
    result.y = position.y + height;
    result.z = position.z;
    return result;
}

PlayerColliders::PlayerColliders(PlayerObject* player)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      mPlayer(player),
      mPosition(&player->mPosition),
      mAngle(&player->mAngle),
      mBodyShape(above(*mPosition, 0.4f), 0.4f),
      mBodyCheckShape(*mPosition, 0.4f),
      mTargetShape(above(*mPosition, 0.5f), 0.5f),
      mMoveCheckShape(above(*mPosition, 0.5f), 1.0f),
      mBodyDelegate(NULL, NULL),
      mIsHit(false),
      mAttackerId(0),
      mHitAttr(NULL),
      mHitAttribute(0x1F),
      mHitCodes(0),
      mTargetDelegate(NULL, NULL),
      mMoveDelegate(NULL, NULL),
      mShieldDelegate(NULL, NULL),
      mShieldFilterDelegate(NULL, NULL),
      mShieldHitAttr(NULL),
      mBodyHitAttr(NULL),
      mIsGroundBody(false),
      mHasHardHit(false),
      mHasMoveContact(false)
{
    mHitPosition.x = 0.0f;
    mHitPosition.y = 0.0f;
    mHitPosition.z = 0.0f;
    mHitCorrection.x = 0.0f;
    mHitCorrection.y = 0.0f;
    mHitCorrection.z = 0.0f;
    mAttackDirection.x = 0.0f;
    mAttackDirection.y = 0.0f;
    mAttackDirection.z = 0.0f;

    // The free targets are a list: each has the next one's address.
    for (s32 i = 0; i < 31; i++) *(PlayerTarget**)&mTargetBuffer[i] = &mTargetBuffer[i + 1];
    *(PlayerTarget**)&mTargetBuffer[31] = NULL;
    mFreeTarget = &mTargetBuffer[0];
    mTargetBufferStart = &mTargetBuffer[0];
    ((sead::PtrArrayImpl*)&mTargets)->setBuffer(32, (void*)mTargetPtrs);

    mBodyShape.update();
    mBodyCollider.mShape = &mBodyShape;
    s32 id = player->mId;
    mBodyCollider.setOwner(&id);
    mBodyCollider.mAttr.mHitKind = cHitKind_Body;
    mBodyCollider.mAttr.mDamageKind = 0;
    mBodyCollider.mAttr.mDamage = 0;
    sCollisionMgr->addGlobalCollider(&mBodyCollider, 8);

    mMoveShape.update();
    mMoveCollider.mShape = &mMoveShape;
    id = player->mId;
    mMoveCollider.setOwner(&id);
    mMoveCollider.mAttr.mHitKind = cHitKind_Body;
    mMoveCollider.mAttr.mDamageKind = 0;
    mMoveCollider.mAttr.mDamage = 0;
    sCollisionMgr->addGlobalCollider(&mMoveCollider, 0xE);

    mBodyCheckShape.mFlags |= 0x400000;
    mBodyDelegate = PlayerCollidersDelegate(this, &PlayerColliders::onBodyContact);
    mTargetDelegate = PlayerCollidersDelegate(this, &PlayerColliders::onTargetContact);
    mMoveDelegate = PlayerCollidersDelegate(this, &PlayerColliders::onMoveContact);
    mShieldDelegate = PlayerCollidersDelegate(this, &PlayerColliders::onShieldContact);
    mShieldFilterDelegate = PlayerCollidersDelegate(this, &PlayerColliders::filterShieldContact);
}
