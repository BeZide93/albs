void EnemySoldier::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemySoldierStateBase::onReactionStart(reaction, damage);
    if (!mHasGuarded) return;
    setKnockBackTurn(-1, 0x7FFF);
    func_004FB134();
    mHasGuarded = false;
    if (mHasShield) {
        setAnim(0xE, 0, false);
    } else {
        setAnim(0xD, 0, false);
    }
    if (reaction != cRT_SmallKnockBack) return;
    switch (mShieldHitKind) {
    case 5: sPlayerMgr->startSwordRecoil(&mPosition, false, 0.3f); break;
    case 8: sPlayerMgr->startHammerRecoil(&mPosition, 0.3f); break;
    case 14: sPlayerMgr->startNetRecoil(&mPosition, 0.3f); break;
    }
}
