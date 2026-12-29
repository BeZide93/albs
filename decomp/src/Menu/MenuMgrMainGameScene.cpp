#include "Menu/MenuMgrMainGameScene.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Menu/GameOver.hpp"
#include "Menu/GameOverStates.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SRCSignBoard.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Message/MessageWindow.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Types.hpp"

bool MenuMgr::hidesMainGameScene()
{
    if ((mFlags & (-0xFEF9)) == 0) {
        MessageWindow* window = mMessageSlot.mWindow;
        if ((!window || ((u8)window->mState == 0 && (u8)window->mNextState == 0) || window->mPositionKind == 2) && !DemoMgr::isDemoStage() && !mGameOver->mIsWaiting) {
            SRCSignBoard* signBoard = mShadowLinkMenu->mSignBoard;
            if ((!signBoard || ((u8)signBoard->mState == 0 && (u8)signBoard->mNextState == 0)) && !mStadium) {
                MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
                MiniGameKind kind = sMiniGameMgr2->mKind;
                if (kind == cMiniGameKind_Treasure) {
                    if (sMiniGameMgr2->mTreasureNumMax <= sMiniGameMgr2->mTreasureNum) return true;
                } else if (kind == cMiniGameKind_Kokko) {
                    return true;
                }
                return false;
            }
        }
    }
    return true;
}

bool MenuMgr::isItemSelectionDone()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return (s32)mainSystemBase;
    return mainSystemBase->isItemSelectionDone();
}

bool MenuMgr::isRaceGoalShown()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) mainSystemBase = (MainSystemBase*)mainSystemBase->mIsRaceGoalShown;
    return (s32)mainSystemBase;
}
