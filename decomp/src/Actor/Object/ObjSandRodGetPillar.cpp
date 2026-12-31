#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

ObjSandPillar* ObjSandRod::getPillar(s32 index)
{
    Actor* actor = sActorMgr->mTable.findById(mPillarIds[safeIndex(index, 16)]);
    return sead::DynamicCast<ObjSandPillar>(actor);
}
