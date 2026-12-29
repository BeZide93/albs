#include "Minigame/MiniGameEndDelegate.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Minigame/MiniGameEnd.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MiniGameEndDelegate::invoke(MiniGameEnd end)
{
    MiniGameMgr* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, end);
    }
}
