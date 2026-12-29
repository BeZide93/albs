#include "Actor/Npc/NpcGameRaceStart.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcGameRaceStateBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/RaceGoalIcon.hpp"
#include "Message/MessageWriterPage.hpp"
#include "Minigame/MiniGameEnd.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void MiniGameMgr::start(MiniGameKind kind, s32 timeLimit, s32 timeLimitHigh)
{
    if ((u32)kind >= 9) return;
    if (mKind != cMiniGameKind_None) end(cMiniGameEnd_Cancel);
    s32 flags = mFlags & ~2;
    mTime = 0;
    mTimeLimit = timeLimit;
    mTimeLimitHigh = timeLimitHigh;
    mIsNewRecord = false;
    mLastTime = 0;
    mLastTimeLeft = -1;
    mScore = 0;
    mKind = kind;
    mFlags = flags & ~4;
    mStartDelegates[kind].invoke();
}

void MiniGameMgr::startRace(u8 level)
{
    s32 records;
    mRaceLevel = level;
    mHasStartedRace = true;
    if (level == 1) {
        records = toFrames((f32)(u32)mHardRaceSeconds);
    } else if (level == 2 && (mRecordFlags & 16) != 0) {
        records = mRecords[4];
    } else {
        records = toFrames((f32)(u32)mRaceSeconds);
    }
    mTimeLimit = records;
    mTimeLimitHigh = 0;
    sMenuMgr->showRaceGoalIcon();
    start(cMiniGameKind_Race, mTimeLimit, mTimeLimitHigh);
}

bool NpcGameRaceStart::updateTalkAction(s32 action)
{
    s32 isDone;
    if (action == 0) {
        sMiniGameMgr->startRace(mRaceLevel);
        MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
        sMiniGameMgr2->mIsRaceOver = false;
        sMiniGameMgr2->mHasStartedRace = true;
        mNpcFlags |= 16;
    } else if (action == 1 && mAnim == 2) {
        isDone = 0;
        return isDone;
    }
    isDone = 1;
    return isDone;
}

s32 NpcGameRaceStart::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 answer;
    if (branch == 0) {
        mAnimResetTimer.mDuration = 0xA;
        mAnimResetTimer.mRate = 0.1f;
        mAnimResetTimer.mTime = 0;
        if (!sMiniGameMgr->isRaceCleared(0)) {
            answer = 0;
            mRaceLevel = 0;
        } else {
            if (sMiniGameMgr->isRaceCleared(1)) {
                mRaceLevel = 2;
                if (!sMiniGameMgr->hasRecord(4)) {
                    mTalker.mNumber0 = 0x5A;
                    mTalker.mNumber1 = 0;
                } else {
                    s32 seconds = toUInt(sMiniGameMgr->getRaceRecordSeconds());
                    f32 recordSeconds = sMiniGameMgr->getRaceRecordSeconds();
                    mTalker.mNumber0 = seconds;
                    mTalker.mNumber1 = toUInt((recordSeconds - (f32)(u32)seconds) * 10.0f);
                }
                return 2;
            }
            answer = 1;
            mRaceLevel = answer;
        }
    } else {
        if (branch != 1 || sMiniGameMgr->mKind != cMiniGameKind_Race) return 0;
        answer = 1;
    }
    return answer;
}

NpcGameRaceStart::~NpcGameRaceStart()
{

}

void MainSystemBase::showRaceGoal()
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap && mContents == fieldMap) mIsRaceGoalShown = true;
}

void MenuMgr::showRaceGoalIcon()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) {
        mainSystemBase->showRaceGoal();
        MainSystemBase* mainSystemBase2 = mMainSystemBase;
        if (mainSystemBase2 && mainSystemBase2->mIsRaceGoalShown) {
            RaceGoalIcon* raceGoalIcon = mRaceGoalIcon;
            if (raceGoalIcon) {
                if ((u8)raceGoalIcon->mState == 0 && (u8)raceGoalIcon->mNextState == 0) raceGoalIcon->mNextState = 1;
                field<u8>(mRaceGoalIcon, 0x94) = 1;
                mRaceGoalIcon->mIsShown = true;
            }
        }
    }
}

f32 MiniGameMgr::getRaceRecordSeconds()
{
    return (mRecordFlags & 16) == 0 ? 0.0f : (f32)(u32)mRecords[4] * 0.016666668f;
}

bool MiniGameMgr::isRaceCleared(s32 level)
{
    s32 v = mClearedRaces & lsl(1, level);
    if (v != 0) v = 1;
    return v;
}

void NpcGameRaceStart::onSpeakStart()
{
    NpcGameRaceStateBase::onSpeakStart();
}
