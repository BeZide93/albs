#include "Actor/Npc/NpcBlacksmithWife.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcStateBaseTypes.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Types.hpp"

bool NpcBlacksmithWife::updateTalkAction(s32 action)
{
    s32 effect[2];
    if (action == 0) {
        if (!mEventPlayer.mEffects) {
            mNoticeEffect.mEvent = NULL;
            mNoticeEffect.mId = 0;
        } else {
            xlink::EventELink* event = mNoticeEffect.mEvent;
            if (event && event->mId == mNoticeEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Notice");
            mNoticeEffect = (*(xlink::HandleELink*)effect);
        }
    }
    return true;
}

void NpcBlacksmithWife::onTalkEnd()
{
    if (isFlagOn(1)) {
        mWaitAnim = 0;
        mTalkAnim = 1;
    }
    NpcStateBase::onTalkEnd();
}

NpcBlacksmithWife::~NpcBlacksmithWife()
{

}
