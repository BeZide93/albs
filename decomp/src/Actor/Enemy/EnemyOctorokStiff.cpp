#include "Actor/Enemy/EnemyOctorok.hpp"
#include "Types.hpp"

// Stands still a while after shooting.
void EnemyOctorok::executeStiff()
{
    if ((s32)mStateMachine.mTimer > 0x23) mStateMachine.change(cState_Turn);
}
