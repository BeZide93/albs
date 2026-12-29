void EnemyJewelRockBossEvent::onDie()
{
    EnemyJewelRock* owner = sead::DynamicCast<EnemyJewelRock>(mOwner);
    if (owner == NULL) return;
    void (EnemyJewelRock::*dieFunction)() = (void (EnemyJewelRock::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
