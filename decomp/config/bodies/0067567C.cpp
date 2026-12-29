void EnemyDegTailBossEvent::onDie()
{
    EnemyDegTail* owner = sead::DynamicCast<EnemyDegTail>(mOwner);
    if (owner == NULL) return;
    void (EnemyDegTail::*dieFunction)() = (void (EnemyDegTail::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
