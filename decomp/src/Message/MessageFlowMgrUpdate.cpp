#include "Event/FlowPlayer.hpp"
#include "Message/MessageFlowMgr.hpp"

void MessageFlowMgr::update()
{
    FlowPlayer* player = mPlayer;
    if (!player) return;
    player->calc();
}
