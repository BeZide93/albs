#include "Actor/Player/PlayerInputReset.hpp"

#include "Actor/Player/PlayerInput.hpp"

void PlayerInput::reset()
{
    mStickLockTimer = 0;
    mStickReturnTimer = 0;
    mStickReturnFrames = 0;
    mStickPower = 0.0f;
    mWallMove = 0.0f;
    mStickAngle = 0;
    mAddedStick.x = 0.0f;
    mAddedStick.y = 0.0f;
}
