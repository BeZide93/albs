#include "Actor/Player/PlayerObject.hpp"

void PlayerObject::onBattleEnd()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsLifeLocked = true;
}
