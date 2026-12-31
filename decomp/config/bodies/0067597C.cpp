void EnemyWirtBodyBossEvent::onDie()
{
    EnemyWirtBody* owner = sead::DynamicCast<EnemyWirtBody>(mOwner);
    if (owner == NULL) return;
    void (EnemyWirtBody::*dieFunction)() = (void (EnemyWirtBody::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
