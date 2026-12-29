#include "Actor/Object/TagItemTalkEvent.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void TagItemTalkEvent::start()
{
    TalkEvent::start();
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        Actor* tagItem = sActorMgr2->mTable.findById(mTagId);
        if (tagItem) {
            field<u8>(tagItem, 0x71F) = 0;
            field<u16>(tagItem, 0x71C) = 0;
        }
    }
}

TagItemTalkEvent::~TagItemTalkEvent()
{

}
