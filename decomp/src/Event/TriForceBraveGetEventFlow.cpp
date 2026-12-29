#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjTriForceBrave.hpp"
#include "Event/TriForceBraveGetEvent.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool TriForceBraveGetEvent::onFlowEvent(s32 kind)
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        Actor* actor = sActorMgr2->mTable.findById(mTriForceId);
        if (actor) return ((ObjTriForceBrave*)actor)->onFlowEvent(kind);
    }
    return true;
}
