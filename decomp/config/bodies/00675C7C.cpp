void EnemyBlackShueyesBossEvent::onDie()
{
    EnemyBlackShueyes* owner = sead::DynamicCast<EnemyBlackShueyes>(mOwner);
    if (owner == NULL) return;
    void (EnemyBlackShueyes::*dieFunction)() = (void (EnemyBlackShueyes::*&)())mDieFunction;
    if (dieFunction != NULL) (owner->*dieFunction)();
}
