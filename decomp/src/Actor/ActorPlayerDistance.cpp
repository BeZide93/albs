#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Types.hpp"

f32 Actor::getPlayerDistanceSq_00521238()
{
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 diffX = playerPosition->x - mPosition.x;
    f32 diffY = playerPosition->y - mPosition.y;
    f32 diffZ = playerPosition->z - mPosition.z;
    return diffX * diffX + diffY * diffY + diffZ * diffZ;
}
