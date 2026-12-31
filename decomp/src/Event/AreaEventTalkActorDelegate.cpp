#include "Event/AreaEventTalkActorDelegate.hpp"

#include "Actor/ActorBase.hpp"
#include "Event/AreaEventTalk.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool AreaEventTalkActorDelegate::invoke(ActorBase* actor)
{
    AreaEventTalk* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(owner, (void*)mFunction, (s32)actor);
    }
    return false;
}
