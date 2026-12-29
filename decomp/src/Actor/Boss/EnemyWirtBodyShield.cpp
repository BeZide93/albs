#include "Actor/Boss/EnemyWirtBodyShield.hpp"

#include "Actor/Boss/EnemyWirtBody.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

sead::Vector3f* EnemyWirtBody::getShieldPosition(s32 shield)
{
    s32 positionIndex = mShieldSlots[safeIndex(shield, 0xF)];
    return &mShieldPositions[safeIndex(positionIndex, 0xF)];
}
