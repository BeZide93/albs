#include "Actor/Enemy/EnemyBase.hpp"
#include "Types.hpp"

void EnemyReaction::setHammerShockGravity(f32 gravity)
{
    if (gravity > 0.0f) mHammerShockGravity = gravity;
}
