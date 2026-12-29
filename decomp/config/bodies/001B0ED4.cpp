EnemyReactionKind EnemySoldier::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (mStateMachine.mState == 11) return cRT_None;        // caught by the Hookshot
    return EnemySoldierStateBase::selectReaction(reaction, damage);
}
