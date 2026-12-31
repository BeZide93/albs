#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjTriForceBrave.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/TriForceBraveGetEvent.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void TriForceBraveGetEvent::end()
{
    FlowEvent::end();
}

void TriForceBraveGetEvent::start()
{
    FlowEvent::start();
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        Actor* actor = sActorMgr2->mTable.findById(mTriForceId);
        if (actor) ((StateMachine<ObjTriForceBrave>*)((u8*)actor + 0x49C))->change(ObjTriForceBrave::cState_GetEvent);
    }
}

TriForceBraveGetEvent::~TriForceBraveGetEvent()
{

}
