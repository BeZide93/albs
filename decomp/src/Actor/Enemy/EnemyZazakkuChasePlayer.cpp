#include "Actor/Enemy/EnemyZazakku.hpp"
#include "Types.hpp"

void EnemyZazakku::enterChasePlayer()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.03f;
    changeAnim(3, -1, 0);
    mStateTimer.mDuration = 0xB4;
    mStateTimer.mRate = 0.0055555557f;
    mStateTimer.mTime = 0;
    mNpcTimer = 0;
}
