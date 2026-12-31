#include "Minigame/MiniGameMgrDisposer.hpp"

#include "Actor/Object/KokkoParts.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

MiniGameMgrDisposer::~MiniGameMgrDisposer()
{
    if (this == sMiniGameMgrDisposer) {
        sMiniGameMgrDisposer = NULL;
        sMiniGameMgr = NULL;
    }
}
