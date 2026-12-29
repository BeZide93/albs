#include "Actor/Enemy/EnemyAmos.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool EnemyAmos::isPlayerOutOfRange(f32 height)
{
    s32 isOutside;
    sead::Vector3f* playerPosition = EnemyBase::getPlayerPosition();
    f32 heightDiff = playerPosition->y - (mStartHeight + height);
    f32 minHeightDiff = (u8)mStateMachine.mState == cState_Wait ? -0.5f : -2.0f;
    if (minHeightDiff < heightDiff && heightDiff < 2.0f && getPlayerDistanceSq() < 100.0f) {
        isOutside = 0;
    } else {
        isOutside = 1;
    }
    return isOutside;
}
