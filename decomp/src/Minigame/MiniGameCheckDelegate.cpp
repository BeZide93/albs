#include "Minigame/MiniGameCheckDelegate.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool MiniGameCheckDelegate::invoke()
{
    MiniGameMgr* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(owner, (void*)mFunction);
    }
    return false;
}
