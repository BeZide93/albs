#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Fades the effect that the handle holds, if it is still there.
void EventPlayer::startEffect(xlink::HandleELink* effect, const char* name)
{
    s32 newEffect[2];
    if (!mEffects) {
        effect->mEvent = NULL;
        effect->mId = 0;
        return;
    }
    xlink::EventELink* event = effect->mEvent;
    if (event && event->mId == effect->mId) event->fade();
    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), mEffects, name);
    *effect = (*(xlink::HandleELink*)newEffect);
}

// Plays events that belong neither to an animation nor to a state.
void EventPlayer::playNamed(const sead::SafeString& name)
{
    playEvents(name, 2, 0.0f);
}
