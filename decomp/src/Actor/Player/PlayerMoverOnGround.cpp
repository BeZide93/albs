#include "Actor/Player/PlayerMover.hpp"
#include "Types.hpp"

bool PlayerMover::isOnGround()
{
    bool countsAsOnGround;
    u8 flags = mGround.mFlags;
    if ((flags & 1) == 0 && (flags & 8) == 0) {
        countsAsOnGround = mCountsAsOnGround;
        if (!countsAsOnGround) return countsAsOnGround;
    }
    countsAsOnGround = true;
    return countsAsOnGround;
}
