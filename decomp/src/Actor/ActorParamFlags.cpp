#include "Actor/ActorParamFlags.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Field/MapFieldParts.hpp"
#include "Menu/MapMgr.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

bool ActorParam::isRemoved()
{
    s16 serial = mSerial;
    if (serial < 0) return false;
    return sMapMgr->isRemoved(serial);
}

bool ActorParam::isRoomSpawn()
{
    s32 spawnKind;
    if (mSerial >= 0) {
        spawnKind = mProfile->mShapeTable.mSpawnKind;
        if (spawnKind == 1) return spawnKind;
    }
    spawnKind = 0;
    return spawnKind;
}

void ActorParam::markRemoved()
{
    s16 serial = mSerial;
    if (serial < 0) return;
    sMapMgr->setRemoved(serial, true);
}

bool ActorParam::isEraseFlagOn()
{
    return sMapMgr->isFlagOn(mEraseFlagNum, mEraseFlagKind);
}

bool ActorParam::isAreaSpawn()
{
    return mSerial >= 0 && mProfile->mShapeTable.mSpawnKind == 2 ? 1 : 0;
}

// The flag that makes it go away is on, or the one that makes it appear is off.
bool ActorParam::isHiddenByFlags()
{
    s32 isHidden;
    bool isAppearing;
    if (mPlacementType != 3) {
        if (sMapMgr->isFlagOn(mEraseFlagNum, mEraseFlagKind)) {
            isHidden = 1;
            return isHidden;
        }
        if (mPlacementType == 7) {
            s32 id = mProfile->mId;
            if (id == cActorId_MapFloatRoom || id == cActorId_MapFloatFloor || id == cActorId_MapFloatAlways || id == cActorId_MapPartsMove) goto L22;
        }
        u16 appearFlagNum = mAppearFlagNum;
        if (appearFlagNum == 0) {
            isAppearing = true;
        } else {
            isAppearing = sMapMgr->isFlagOn(appearFlagNum, mAppearFlagKind);
        }
        return isAppearing ^ 1;
    }
L22:;
    isHidden = 0;
    return isHidden;
}
