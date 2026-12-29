#include "Actor/ActorParamSpawn.hpp"

#include "Actor/ActorParam.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Field/MapFieldParts.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

// Made again whenever its room is entered, not only with the map.
bool ActorParam::isRespawning()
{
    s32 spawnKind;
    if (mSerial < 0) {
        spawnKind = 0;
    } else {
        spawnKind = mProfile->mShapeTable.mSpawnKind;
        if (spawnKind != 0) spawnKind = 1;
    }
    return spawnKind;
}

bool ActorParam::isMass()
{
    return mSerial >= 0 && mPlacementType == 9 ? 1 : 0;
}

bool ActorParam::hasShapeTable()
{
    bool isValid = mProfile->mShapeTable.mIsValid;
    if (isValid != 1) isValid = false;
    return isValid;
}

bool ActorParam::isAppearFlagOn()
{
    u16 appearFlagNum = mAppearFlagNum;
    if (appearFlagNum == 0) return true;
    return sMapMgr->isFlagOn(appearFlagNum, mAppearFlagKind);
}

bool ActorParam::isFlagOn(s32 index)
{
    return sMapMgr->isFlagOn(mFlagNums[index], mFlagKinds[index]);
}

bool MassRemovedFlags::isRemoved(s32 index)
{
    s32 stage = mStage;
    StageMassFlags* stageFlags = mStageFlags;
    s32 stageNum = mStageNum;
    if ((u32)stageNum > (u32)stage) stageFlags = &stageFlags[stage];
    s32 flag = stageFlags->mFlags[((u32)index >> 5)] & lsl(1, index & 0x1F);
    if (flag != 0) flag = 1;
    return flag;
}
