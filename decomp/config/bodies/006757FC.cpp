void EnemySandBossEvent::onDie()
{
    EnemySandBoss* owner = sead::DynamicCast<EnemySandBoss>(mOwner);
    if (owner == NULL) return;
    void (EnemySandBoss::*dieFunction)() = (void (EnemySandBoss::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
