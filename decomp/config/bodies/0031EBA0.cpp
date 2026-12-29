bool PlayerStateSword::onContact(ContactInfo* contact)
{
    sead::DynamicCast<Actor>(sActorMgr->mTable.findById(contact->mOtherId));    // the result isn't used
    if (contact->mOtherId == mMover->mGround.mActorId && (contact->mOtherFlags & 0x800000)) return false;

    s16 state = mStateMgr->mState;
    if (state == cPlayerState_CutRF || state == cPlayerState_SwordBrace || state == cPlayerState_SwordWalk || state == cPlayerState_SwordCompete) {
        sead::Vector3f toOther;
        toOther.setSub(contact->mOtherPosition, *mPosition);
        sead::Vector3f direction = toOther;
        direction.normalize();
        sead::Vector3f forward;
        makeVector(&forward, *mAngle, 1.0f);
        forward.y = 0.0f;
        if (direction.x * forward.x + direction.y * forward.y + direction.z * forward.z < 0.0f) return false;
    }

    mPlayer->mWallMaterial = (contact->mAttribute & 0x7E0) >> 5;
    s32 material = (contact->mAttribute & 0x7E0) >> 5;
    if (material != cMaterial_Default && material != cMaterial_Grass) reflectContactWeapon(contact, unk11C);

    switch (mStateMgr->mState) {
    case cPlayerState_CutRF:
        mCancelsBrace = true;
        mCancelsBrace = !(contact->mOtherFlags & 1);
        break;
    case cPlayerState_SwordBrace:
    case cPlayerState_SwordWalk:
        mCancelsBrace = !(contact->mOtherFlags & 1);
        if (contact->mOtherFlags & 4) break;
        if (mCancelsBrace) {
            mChargeEffect.fade();
            mTerritoryEffect.fade();
        }
        changeState(cPlayerState_SwordCompete);
        break;
    }
    return true;
}
