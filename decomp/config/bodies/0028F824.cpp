bool PlayerStateMgr::grabByLikeLike(sead::Matrix34f* matrix, bool struggles, s32 damage)
{
    if (mState != cPlayerState_DamageGrabLikeLike && mState != cPlayerState_DamageChewUpLikeLike) {
        if ((sPlayerStateInfos[mState].mFlags & 0x100) || mPlayer->mWallInfo.mScale != 1.0f) return false;
        PlayerDamageArg* arg = (PlayerDamageArg*)mCurrentState->changeState(cPlayerState_DamageGrabLikeLike);
        if (arg == NULL) return false;
        arg->mLikeLikeDamage = damage;
        return true;
    }
    sead::DynamicCast<PlayerStateDamage>(mCurrentState)->setLikeLikeMatrix(matrix, struggles);
    return true;
}
