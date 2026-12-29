#include "Actor/Enemy/EnemyHinoxCharge.hpp"
#include "Types.hpp"

void EnemyHinoxCharge::executeRunEd()
{
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyHinoxCharge::executeRunSt()
{
    if (isAnimEnd()) mStateMachine.change(cState_Walk);
}

void EnemyHinoxCharge::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyHinoxCharge::executeStandby()
{

}
