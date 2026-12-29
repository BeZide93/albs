#include "Actor/Enemy/EnemyOmugai.hpp"

void EnemyOmugai::enterReaction()
{
    if (mHasShell != 1) return;
    setKnockBackAnim(0xC, 0, 0x7FFF);
}
