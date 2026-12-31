void EnemySoldierStateBase::exitAppearAfter(SoldierBaseState next)
{
    mFlags &= ~2;
    mEnemyFlags |= 0x130;
    if (next != cSoldierBaseState_AppearAfter) {
        mEnemyFlags |= 0x80;
        mWatchesForPlayer = true;
        mIsAppearing = false;
        mIsAlert = true;
    }
}
