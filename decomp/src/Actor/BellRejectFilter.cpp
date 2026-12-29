#include "Actor/BellRejectFilter.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

bool BellRejectFilter::isMatch(Actor* actor)
{
    sead::Vector3f halfSize;
    sead::Vector3f half;
    sead::Vector3f maxCorner;
    f32 x;
    f32 y;
    s32 isInside;
    s32 actorId = actor->getActorId();
    if (actorId == cActorId_AreaBellReject) {
        Actor* area = actor;
        s32 v2 = area->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)Actor::getRuntimeTypeInfoStatic());
        half.x = 0.5f;
        half.y = 1.0f;
        if (v2 == 0) area = NULL;
        half.z = 0.5f;
        multiplyComponents(&halfSize, &actor->mStartScale, &half);
        f32 minX = area->mPosition.x - halfSize.x;
        f32 minY = area->mPosition.y - 0.03f;
        f32 minZ = area->mPosition.z - halfSize.z;
        maxCorner.setAdd(area->mPosition, halfSize);
        f32 maxX = maxCorner.x;
        y = maxCorner.y;
        f32 maxZ = maxCorner.z;
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        f32 playerX = playerPosition->x;
        if (minX <= playerX && playerX <= maxX) {
            f32 playerY = playerPosition->y;
            if (minY <= playerY && playerY <= y) {
                f32 playerZ = playerPosition->z;
                if (minZ <= playerZ && playerZ <= maxZ) {
                    isInside = 1;
                    return isInside;
                }
            }
        }
    }
    isInside = 0;
    return isInside;
}
