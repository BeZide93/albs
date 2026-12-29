#include "Actor/Player/PlayerInput.hpp"

void PlayerInput::lockStick()
{
    mStickReturnFrames = 0x1E;
    mStickLockTimer = 0x14;
    mStickReturnTimer = 0x1E;
}
