bool PickupItem::onTouch(ContactInfo* info)
{
    if (sPlayerMgr != NULL) sPlayerMgr->onPickupItemTouch();
    if (!mCanTake || info->mOtherAttr == NULL) return false;

    s32 otherId = info->mOtherId;
    HitKind hitKind = info->mOtherAttr->mHitKind;
    if (mPullerId == 0 && (hitKind == cHitKind_HookShot || hitKind == cHitKind_Boomerang)) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor == NULL) return false;
        bool isReturning;
        if (hitKind == cHitKind_HookShot) {
            ObjHookShot* hookShot = sead::DynamicCast<ObjHookShot>(actor);
            isReturning = hookShot != NULL && hookShot->startReturn();
        } else {
            ObjBoomerangBase* boomerang = sead::DynamicCast<ObjBoomerangBase>(actor);
            isReturning = boomerang != NULL && boomerang->startReturn();
        }
        if (isReturning) {
            mVanishState = 0;
            mPullerId = otherId;
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            onPullStart();
        }
        return true;
    }

    if (hitKind == cHitKind_Sword || hitKind == 17) {
        if (isPlayerId(&info->mOtherId)) {
            if (mIsDead) return false;
            if (onPlayerTouch(hitKind)) return true;
        } else {
            Actor* actor = sActorMgr->mTable.findById(otherId);
            if (actor == NULL) return false;
            EnemyShadowLink* shadowLink = sead::DynamicCast<EnemyShadowLink>(actor);
            if (shadowLink != NULL && onShadowLinkTouch(shadowLink)) return true;
        }
    }

    if (hitKind != cHitKind_Net || mItemNum == 0) return false;
    if (unk42A == 0) {
        mNetState = 1;
    } else {
        ShadowLinkItem content;
        switch (mItemNum) {
        case cBottleContent_Heart:
            content = cShadowLinkItem_Heart;
            break;
        case cBottleContent_AppleRed:
            content = cShadowLinkItem_AppleRed;
            break;
        case cBottleContent_AppleGreen:
            content = cShadowLinkItem_AppleGreen;
            break;
        default:
            return true;
        }
        if (!sShadowLinkMgr->fillBottle(info->mOtherId, content)) return true;
        mIsDead = true;
    }
    if (isPlayerId(&info->mOtherId)) {
        sSoundMgr->playSystemSE("SE_PL_Net_GET", NULL);
    } else {
        sSoundMgr->playShadowLinkSE("SE_PL_Net_GET", NULL);
    }
    return true;
}
