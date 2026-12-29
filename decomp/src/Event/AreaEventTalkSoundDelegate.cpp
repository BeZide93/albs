#include "Event/AreaEventTalkSoundDelegate.hpp"

#include "Event/AreaEventTalk.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 AreaEventTalkSoundDelegate::invoke(void* arg)
{
    AreaEventTalk* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return 0;
        }
        return pcall<s32>(owner, (void*)mFunction, arg);
    }
    return 0;
}
