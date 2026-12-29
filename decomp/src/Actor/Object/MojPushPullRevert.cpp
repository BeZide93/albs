#include "Actor/Object/MojPushPull.hpp"

void MojPushPull::enterRevert()
{
    turnBack();
    setMoveVelocity(mMoveDirection, mMoveSpeed);
}
