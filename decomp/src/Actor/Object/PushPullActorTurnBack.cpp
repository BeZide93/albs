#include "Actor/Object/PushPullActor.hpp"
#include "Types.hpp"

void PushPullActor::turnBack()
{
    mTargetPosition = mPrevTargetPosition;
    s8 moveDirection = mMoveDirection;
    mMoveDirection = (u32)moveDirection < 4 ? moveDirection + 2 & 3 : -1;
}
