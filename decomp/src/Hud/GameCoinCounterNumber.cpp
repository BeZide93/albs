#include "Hud/GameCoinCounterNumber.hpp"

#include "Actor/Npc/NpcHintGhost.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/GameCoinCounter.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/GameCoinThread.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

s32 GameCoinCounter::isHeld()
{
    s32 v = sMenuMgr->mCounterDisplay->mFlags & 16;
    if (v != 0) v = 1;
    return v;
}

s32 GameCoinCounter::getNumber()
{
    GameCoinThread* gameCoinThread = sSceneMgr->mGameCoinThread;
    return gameCoinThread->mIsCoinNumRead ? gameCoinThread->mCoinNum : -1;
}

sead::SafeString* GameCoinCounter::getPaneName()
{
    return &sGameCoinCounterNumberPaneName;
}
