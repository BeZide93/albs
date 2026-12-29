#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Math/Vector.hpp"

// The Circle Pad is pushed nearly all the way, in the direction of the position.
bool PlayerObject::isPushingToward(sead::Vector3f* position)
{
    if (mInput->mStickPower <= 0.9f) return false;
    return isFacing(position);
}
