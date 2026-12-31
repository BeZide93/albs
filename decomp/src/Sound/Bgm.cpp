#include "Sound/Bgm.hpp"

#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Types.hpp"

void Bgm::reset()
{
    mFlags = 0;
    mStep = 0;
    mNextSoundId = -1;
    mStartDelay = 0;
    mStartOffset = 0;
    mPlayFrames = 0;
    mLoopCheckPosition = 0;
    mSyncStartFrame = 0;
    mLastPosition = 0;
    mSyncWaitFrames = 0;
    mTrackMask = 1;
    mSampleRate = 0x8000;
    mIsStarted = false;
    mIsPaused = false;
    mIsPausedForInterruption = false;
    mIsPausedForSync = false;
    mWaitsForInterruption = false;
    mWaitsForEvent = false;
    mIsInterrupting = false;
    mIsLoop = false;
    mKeepsVolumeInTalk = false;
    mStateMachine.change(0);
}

Bgm::Bgm(BgmMgr* mgr)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mMgr = mgr;
    mHandle.mSound = NULL;
    mStartResult = 0xFF;
    mFlags = 0;
    mStep = 0;
    mNextSoundId = -1;
    mStartDelay = 0;
    mStartOffset = 0;
    mPlayFrames = 0;
    mLoopCheckPosition = 0;
    mSyncStartFrame = 0;
    mLastPosition = 0;
    mSyncWaitFrames = 0;
    mTrackMask = 1;
    mSampleRate = 0x8000;
    mIsStarted = false;
    mIsPaused = false;
    mIsPausedForInterruption = false;
    mIsPausedForSync = false;
    mWaitsForInterruption = false;
    mWaitsForEvent = false;
    mIsInterrupting = false;
    mIsLoop = false;
    mKeepsVolumeInTalk = false;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(0, "cState_Normal", NULL, &Bgm::executeNormal, NULL);
    mStateMachine.registerState(1, "cState_BardSong", NULL, &Bgm::executeBardSong, NULL);
    mStateMachine.registerState(2, "cState_DemoFrameCheck", &Bgm::enterDemoFrameCheck, &Bgm::executeDemoFrameCheck, NULL);
    mStateMachine.registerState(3, "cState_StaffCredit", &Bgm::enterStaffCredit, &Bgm::executeStaffCredit, NULL);
    mStateMachine.registerState(4, "cState_Race", &Bgm::enterRace, &Bgm::executeRace, NULL);
    mStateMachine.registerState(5, "cState_KinSta", &Bgm::enterKinSta, &Bgm::executeKinSta, NULL);
    mStateMachine.registerState(6, "cState_EventZora", &Bgm::enterEventZora, &Bgm::executeEventZora, NULL);
    mStateMachine.registerState(7, "cState_DungionCastle", NULL, &Bgm::executeDungionCastle, NULL);
    mStateMachine.registerState(8, "cState_EventTriforce", NULL, &Bgm::executeEventTriforce, NULL);
    mStateMachine.registerState(9, "cState_BossMediumGanon2nd", &Bgm::enterBossMediumGanon2nd, &Bgm::executeBossMediumGanon2nd, NULL);
    mStateMachine.registerState(10, "cState_BossMediumGanon2ndEvent", &Bgm::enterBossMediumGanon2ndEvent, &Bgm::executeBossMediumGanon2ndEvent, NULL);
    mStateMachine.change(0);
}
