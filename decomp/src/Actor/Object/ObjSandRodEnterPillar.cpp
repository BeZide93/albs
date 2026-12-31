#include "Actor/Object/ObjSandRod.hpp"

void ObjSandRod::enterPillar()
{
    mTimer.mDuration = 0x168;
    mTimer.mRate = 0.0027777778f;
    mTimer.mTime = 0;
}
