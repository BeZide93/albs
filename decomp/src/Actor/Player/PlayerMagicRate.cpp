#include "Actor/Player/PlayerMagic.hpp"
#include "Types.hpp"

f32 PlayerMagic::getRate()
{
    f32 maxAmount = (mIsExtended ? 15.0f : 10.0f) * 60.0f;
    f32 amount = mAmount;
    if (amount > maxAmount) amount = maxAmount;
    return 1.0f / maxAmount * amount;
}
