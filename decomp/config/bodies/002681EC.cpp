f32 EnemyJewelRock::getDamageRate(HitInfo* hit)
{
    HitKind kind = hit->mKind;
    mIsHitEffective = false;
    if (getShapeCode(mHitBody == 0 ? mBodyShape : mBody2Shape) == 7) return 0.0f;
    if (sEventMgr->mCurrent != NULL) return 0.0f;

    if (kind == 16) {
        if (mJewelParts[0].mLife > 0) {
            damagePart(0, 48, cHitKind_Bomb, false);
            for (s32 i = 0; i < 2; i++) mMasks[safeIndex(i, 2)]->mModel->setVisible(i == 1);
            mBlinkTimer.start(12);
            return 0.0f;
        }
        if (!isLit()) {
            mSwings.start();
            return 0.0f;
        }
        mSwings.start();
        if (mJewelParts[0].mLife <= 0 && mHeadDamage < 24) mHeadDamage += hit->mDamage;
        mIsHitEffective = true;
        mIsHurt = true;
        return 1.0f;
    }

    sead::Vector3f position;
    if (mJewelParts[0].mLife > 0) {
        getHitPosition(&position, &hit->mAttackerId, kind, &hit->mPosition);
        s32 part = findNearestPart(&position);
        if (mJewelParts[safeIndex(part, 5)].mLife > 0) {
            if (kind == cHitKind_Bomb || kind == 0) {
                damagePart(part, hit->mDamage, kind, false);
                mIsHitEffective = true;
                mBlinkTimer.start(12);
                return 0.0f;
            }
            if (kind == cHitKind_Hammer || kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) {
                reflect(kind, false);
                setInvincible(kind, (s8)hit->mElement);
                return 0.0f;
            }
        } else if (mJewelParts[0].mLife <= 0) {
            mIsHitEffective = true;
            return 1.0f;
        }
        reflect(kind, false);
        return 0.0f;
    }

    if (isLit()) {
        getHitPosition(&position, &hit->mAttackerId, kind, &hit->mPosition);
        if (isNearHead(&position)) {
            mHitCount++;
            mSwings.start();
            if (mJewelParts[0].mLife <= 0 && mHeadDamage < 24) mHeadDamage += kind != 0 ? hit->mDamage : 4;
            if (kind == 0) {
                mIsHitEffective = true;
                mIsHurt = true;
                return 0.34f;
            }
            if (kind == cHitKind_Bomb || kind == cHitKind_Ice) {
                mIsHitEffective = true;
                mIsHurt = true;
                return 1.0f;
            }
            if (kind == cHitKind_Hammer || kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) {
                mIsHitEffective = true;
                mIsHurt = true;
                setInvincible(kind, (s8)hit->mElement);
                return 1.0f;
            }
            mBlinkTimer.start(12);
            reflect(kind, false);
            setInvincible(kind, (s8)hit->mElement);
            return 1.0f;
        }
    }
    reflect(kind, true);
    setInvincible(kind, (s8)hit->mElement);
    return 0.0f;
}
