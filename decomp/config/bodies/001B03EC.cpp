void EnemySoldier::loseShield()
{
    dropShield();
    mStateMachine.change(9);
}
