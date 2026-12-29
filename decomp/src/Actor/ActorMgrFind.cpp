#include "Actor/ActorMgrFind.hpp"

#include "Actor/ActorBase.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

ActorBase** ActorMgr::findNextActor(s32 actorId, ActorBase** from)
{
    s32 filter[3];
    field<s32>(filter, 0x4) = actorId;
    field<s32>(filter, 0x0) = (s32)data_006E5CD0;
    return mTable.findNextIf(filter, from);
}

s32 ActorMgr::countActors(s32 actorId)
{
    s32 filter[3];
    field<s32>(filter, 0x4) = actorId;
    field<s32>(filter, 0x0) = (s32)data_006E5CD0;
    return mTable.countIf(filter);
}
