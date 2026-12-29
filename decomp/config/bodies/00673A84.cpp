void EnemySoldierStateBase::executeAppear()
{
    if (mWaitFrames != 0) return;
    if ((mFlags & 2) != 0) {
        mStateMachine.change(cSoldierBaseState_AppearAfter);
        return;
    }
    void (EnemySoldier::*onFound)() = (void (EnemySoldier::*&)())mOnFound;
    if (onFound != NULL) {
        EnemySoldier* soldier = sead::DynamicCast<EnemySoldier, EnemySoldierType>(this);
        if (soldier != NULL) {
            (soldier->*onFound)();
            return;
        }
    }
    mStateMachine.change(cSoldierBaseState_Find);
}
