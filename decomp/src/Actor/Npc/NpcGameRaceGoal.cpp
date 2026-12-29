#include "Actor/Npc/NpcGameRaceGoal.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Minigame/MiniGameEnd.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MiniGameMgr::endByTimeUp()
{
    end(cMiniGameEnd_TimeUp);
}

void MiniGameMgr::setRaceCleared(s32 level)
{
    if ((u32)level < 3) mClearedRaces |= lsl(1, level);
}

bool NpcGameRaceGoal::updateTalkAction(s32 action)
{
    s32 isDone;
    if (action == 0) {
        if (!sMiniGameMgr->mIsRaceOver) {
            sMenuMgr->showMiniGameText(2);
            sSoundMgr->stopBgm(0xF);
            sSoundMgr->playSE(sead::SafeString("SE_S_RACE_GOAL"), NULL);
            MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
            bool hasRungBell = sMiniGameMgr2->mHasRungBell;
            mHasRungBell = hasRungBell;
            if (hasRungBell == 1) {
                sMiniGameMgr2->endByTimeUp();
            } else {
                sMiniGameMgr2->setRaceCleared(mRaceLevel);
                sMiniGameMgr->finish();
                s32 seconds = sMiniGameMgr->getRaceSecondsPart();
                s32 raceCentisecondsPart = sMiniGameMgr->getRaceCentisecondsPart();
                mTalker.mNumber0 = seconds;
                s32 tenths = (s16)raceCentisecondsPart * (s16)0x6667;
                mTalker.mNumber1 = (tenths >> 0x12) - (tenths >> 0x1F);
            }
            sMiniGameMgr->mIsRaceOver = true;
            sSoundMgr->playLocationBgm(0x1E, true);
        }
    } else if (action == 1 && mAnim == 2) {
        isDone = 0;
        return isDone;
    }
    isDone = 1;
    return isDone;
}

s32 NpcGameRaceGoal::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    switch (branch) {
    case 0:
        if (sMiniGameMgr->mRaceLevel == 0 || sMiniGameMgr->mRaceLevel == 1) return sMiniGameMgr->mRaceLevel;
        return 2;
    case 1:
        if (sMiniGameMgr->mKind == cMiniGameKind_Race) return sMiniGameMgr->mIsRaceOver ? 2 : 0;
        if (sMiniGameMgr->mIsRaceOver) return 2;
        sMiniGameMgr->mIsRaceOver = true;
        return 1;
    case 2:
        return mHasRungBell == true;
    default:
        return 0;
    }
}

NpcGameRaceGoal::~NpcGameRaceGoal()
{

}

s32 MiniGameMgr::getRaceSecondsPart()
{
    return (s16)toInt((f32)(u32)mLastTime * 0.016666668f);
}

s32 MiniGameMgr::getRaceCentisecondsPart()
{
    s32 v = (s16)toInt((f32)(u32)mLastTime * 0.016666668f * 100.0f);
    s32 v2 = (s32)(((s64)0x51EB851F * v) >> 32);
    return v + (((v2 >> 5) - (v2 >> 0x1F)) * (-0x19) << 2);
}
