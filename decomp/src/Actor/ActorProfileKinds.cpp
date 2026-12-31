#include "Actor/ActorProfileKinds.hpp"

#include "Actor/ActorModelKind.hpp"
#include "Actor/ActorModelNum.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Field/MapFieldParts.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 ActorProfile::findModelResource(const sead::SafeString& name)
{
    sead::SafeString* safeString = getActorModelFileNames(mId);
    if (safeString) {
        s32 actorModelNum = getActorModelNum(mId);
        s32 i = 0;
        if (actorModelNum != 0) {
            while (!safeString->isEqual(name)) {
                i++;
                safeString = (sead::SafeString*)((u8*)safeString + 0x8);
                if ((u32)i >= (u32)actorModelNum) return -1;
            }
            return i;
        }
    }
    return -1;
}

bool ActorProfile::isMap()
{
    s32 id = mId;
    return id != cActorId_MapField && id != cActorId_MapFixed && id != cActorId_MapDungeon && id != cActorId_MapFloatRoom && id != cActorId_MapBlock && id != cActorId_MojFloorBreakHera && id != cActorId_AreaChangeScene ? 0 : 1;
}

bool ActorProfile::isMapVR()
{
    s32 id = mId;
    return id != cActorId_MapVRSimple && id != cActorId_MapVRHera && id != cActorId_MapVRSky ? 0 : 1;
}
