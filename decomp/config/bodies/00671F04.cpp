void EnemyShooterStateBase::executeAppear()
{
    if (mWaitFrames != 0) return;
    if ((mFlags & 2) != 0) {
        mStateMachine.change(cSoldierBaseState_AppearAfter);
        return;
    }
    void (EnemyShooter::*onFound)() = (void (EnemyShooter::*&)())mOnFound;
    if (onFound != NULL) {
        EnemyShooter* shooter = sead::DynamicCast<EnemyShooter>(this);
        if (shooter != NULL) {
            (shooter->*onFound)();
            return;
        }
    }
    mStateMachine.change(cSoldierBaseState_Find);
}
