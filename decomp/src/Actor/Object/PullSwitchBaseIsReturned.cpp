#include "Actor/Object/PullSwitchBase.hpp"

bool PullSwitchBase::isReturned()
{
    return mHandlePosition.x == mHandleStartPosition.x && mHandlePosition.z == mHandleStartPosition.z ? 1 : 0;
}
