#include "Scene/StageMgrWarp.hpp"

#include "Actor/AreaLoad.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

void StageMgr::requestWarp(StageLocation* location)
{
    mIsChangeRequested = true;
    s32 v = field<s32>(location, 0x0);
    s32 stage = location->mStage;
    field<s32>(this, 0x5C) = field<s32>(location, 0x8);
    field<s32>(this, 0x54) = v;
    mRequestedLocation.mStage = stage;
}
