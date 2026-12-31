#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void MiniGameMgr::startGame(MiniGameKind kind, s32 timeLimit, s32 timeLimitHigh)
{
    start(kind, timeLimit, timeLimitHigh);
}
