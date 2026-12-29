#include "Actor/Enemy/EnemyHockBockBullet.hpp"

void EnemyHockBockBullet::executeDie()
{
    mEnemyFlags |= 0x2000;
}
