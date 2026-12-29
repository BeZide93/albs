void EnemyMediumGanonBossEvent::onDie()
{
    EnemyMediumGanon* owner = sead::DynamicCast<EnemyMediumGanon>(mOwner);
    if (owner == NULL) return;
    void (EnemyMediumGanon::*dieFunction)() = (void (EnemyMediumGanon::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
