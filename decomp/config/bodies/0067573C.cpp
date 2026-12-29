void EnemyDeguRockBossEvent::onDie()
{
    EnemyDeguRock* owner = sead::DynamicCast<EnemyDeguRock>(mOwner);
    if (owner == NULL) return;
    void (EnemyDeguRock::*dieFunction)() = (void (EnemyDeguRock::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
