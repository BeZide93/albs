#include "Actor/Object/MassReach.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// A cut reaches no farther than the nearest thing it has hit; the kinds 2 to 4 reach everything.
bool isInSwordReach(s32 swordKind, sead::Vector3f* position)
{
    s32 isInReach;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        f32 swordReach2 = sPlayerMgr2->getSwordReach();
        if ((u8)swordKind != 2 && (u8)swordKind != 3 && (u8)swordKind != 4) {
            f32 diffX = position->x - playerPosition->x;
            f32 diffZ = position->z - playerPosition->z;
            f32 distanceSq = diffX * diffX + diffZ * diffZ;
            if (distanceSq > swordReach2 * swordReach2) {
                isInReach = 0;
                return isInReach;
            }
            sPlayerMgr2->setSwordReach(__builtin_sqrtf(distanceSq) + 0.5f);
        }
    }
    isInReach = 1;
    return isInReach;
}
