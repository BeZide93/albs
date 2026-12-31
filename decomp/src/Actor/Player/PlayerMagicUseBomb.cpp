#include "Actor/Player/PlayerMagic.hpp"
#include "Types.hpp"

void PlayerMagic::useBomb()
{
    f32 amount = mAmount;
    mRecoverDelay = 0x3C;
    mAmount = amount - 300.0f;
}

void PlayerMagic::setExtended(bool isExtended)
{
    mIsExtended = isExtended;
    mAmount = (isExtended ? 15.0f : 10.0f) * 60.0f;
}
