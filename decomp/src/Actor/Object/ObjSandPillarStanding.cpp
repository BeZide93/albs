#include "Actor/Object/ObjSandPillar.hpp"
#include "Types.hpp"

bool ObjSandPillar::isStanding()
{
    s8 state = mStateMachine.mState;
    return (state == 1 || state == 2) && !mIsRiseMeshVisible ? 1 : 0;
}
