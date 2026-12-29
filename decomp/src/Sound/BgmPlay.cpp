#include "Sound/BgmPlay.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Event/LMS_Color.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStaffroll.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/StageSoundKind.hpp"
#include "Sound/StartInfo.hpp"
#include "Sound/StreamSound.hpp"
#include "Sound/StreamSoundHandleDetach.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 sStaffCreditPositions[12];
extern const char* sBgmNameBossMediumGanon2ndLast;
extern const char* sFanfareTriforceName;

s32 Bgm::getPlaySamplePosition()
{
    s32 streamHandle[1];
    new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
    nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle, 0x0);
    if (!streamSound) {
        ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
        return -1;
    }
    s32 samplePosition = streamSound->getPlaySamplePosition();
    ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
    return samplePosition;
}

// The pictures of the staff roll turn at fixed places of the music.
void Bgm::executeStaffCredit()
{
    s32 turnPositions[12];
    s32 streamHandle[1];
    if (sSceneMgr->mSceneKind == cSceneKind_Staffroll) {
        sead::TaskBase* scene = sStageMgr->mScene;
        if (scene) {
            new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
            nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle, 0x0);
            if (!streamSound) {
                mStateMachine.change(0);
            } else {
                s32 playSamplePosition = streamSound->getPlaySamplePosition();
                resumeWhenInSync(playSamplePosition, true);
                if (mIsLoop) {
                    u32 lastPosition = mLastPosition;
                    if (mLoopCheckPosition <= lastPosition && lastPosition > (u32)playSamplePosition) mStateMachine.change(0);
                }
                mLastPosition = playSamplePosition;
            }
            ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
            f32 sStaffCreditPositions2 = flt(sStaffCreditPositions[1]);
            f32 sStaffCreditPositions3 = flt(sStaffCreditPositions[2]);
            f32 sStaffCreditPositions4 = flt(sStaffCreditPositions[3]);
            f32 sStaffCreditPositions5 = flt(sStaffCreditPositions[4]);
            f32 sStaffCreditPositions6 = flt(sStaffCreditPositions[5]);
            f32 sStaffCreditPositions7 = flt(sStaffCreditPositions[6]);
            f32 sStaffCreditPositions8 = flt(sStaffCreditPositions[7]);
            (f32&)turnPositions[0] = flt(sStaffCreditPositions[0]);
            (f32&)turnPositions[1] = sStaffCreditPositions2;
            (f32&)turnPositions[2] = sStaffCreditPositions3;
            (f32&)turnPositions[3] = sStaffCreditPositions4;
            (f32&)turnPositions[4] = sStaffCreditPositions5;
            (f32&)turnPositions[5] = sStaffCreditPositions6;
            (f32&)turnPositions[6] = sStaffCreditPositions7;
            (f32&)turnPositions[7] = sStaffCreditPositions8;
            s32 sStaffCreditPositions9 = sStaffCreditPositions[8];
            s32 sStaffCreditPositions10 = sStaffCreditPositions[9];
            s32 sStaffCreditPositions11 = sStaffCreditPositions[10];
            turnPositions[11] = sStaffCreditPositions[11];
            turnPositions[8] = sStaffCreditPositions9;
            turnPositions[9] = sStaffCreditPositions10;
            turnPositions[10] = sStaffCreditPositions11;
            s32 step = mStep;
            if (step >= 0xC || (u32)turnPositions[step] > mLastPosition || !((TaskStaffroll*)scene)->turnPicture()) return;
            mStep++;
            return;
        }
    }
    mStateMachine.change(0);
}

void Bgm::start(s32 delay)
{
    if (!mIsStarted) {
        if (!mWaitsForInterruption && !mWaitsForEvent) {
            if (delay <= 0) {
                if (!mHandle.isAttachedSound()) return;
                nw::snd::internal::BasicSound* sound = mHandle.mSound;
                if (sound) sound->start();
                nw::snd::internal::BasicSound* sound2 = mHandle.mSound;
                if (sound2) delay = sound2->mSoundId;
                if (!sound2) delay = -1;
                onStart(delay);
                return;
            }
        } else if (delay <= 0) {
            delay = 1;
        }
        mStartDelay = delay;
    }
}

void Bgm::executeDungionCastle()
{
    if (sSoundMgr->isEnvSoundKind(cStageSoundKind_FieldCastleHyrule) && sPlayerMgr->mPlayerPosition->y < 1.0f) {
        sSoundMgr->playLocationBgm_004EB908(0x3C, true);
        sSoundMgr->clearKeptCourses();
        sSoundMgr->stopBgm(sead::SafeString(sBgmNameDungeonCastle), 0x1E);
    }
}

void Bgm::executeEventTriforce()
{
    s32 step = mStep;
    if (step == 0) {
        f32 y = sPlayerMgr->mPlayerPosition->y;
        if (y <= 18.0f) {
            if (y <= 8.0f) {
                mHandle.setVolume(0, 1.0f);
            } else {
                mHandle.setVolume(0, 1.0f - (y - 8.0f) * 0.1f);
            }
        } else {
            mHandle.setVolume(0, 0.0f);
        }
        if (!sSoundMgr->isBgmInterruptedBy(sFanfareTriforceName)) return;
    } else {
        if (step != 1 || (sSoundMgr->isBgmInterruptedBy(sFanfareTriforceName) ^ 1) == 0) return;
        mHandle.setVolume(0x3C, 1.0f);
    }
    mStep++;
}

void Bgm::enterEventZora()
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2 && sEventMgr2->mCurrent) {
        mTrackMask = 2;
        mKeepsVolumeInTalk = true;
    }
}

void Bgm::executeDemoFrameCheck()
{
    s32 streamHandle[1];
    new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
    nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle, 0x0);
    if (!streamSound) {
        mStateMachine.change(0);
    } else {
        s32 playSamplePosition = streamSound->getPlaySamplePosition();
        resumeWhenInSync(playSamplePosition, true);
        if (mIsLoop) {
            u32 lastPosition = mLastPosition;
            if (mLoopCheckPosition <= lastPosition && lastPosition > (u32)playSamplePosition) mStateMachine.change(0);
        }
        mLastPosition = playSamplePosition;
    }
    ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
}

void Bgm::enterStaffCredit()
{
    if (!sDemoMgr && sSceneMgr->mSceneKind != cSceneKind_Staffroll) {
        mStateMachine.change(0);
        return;
    }
    mSyncStartFrame = sSoundMgr->mFrame;
    mSyncWaitFrames = 0;
}

void Bgm::executeBossMediumGanon2nd()
{
    s32 streamHandle[1];
    s32 samplePosition;
    if (mStep == 1) {
        s32 isBeforeLoop = 0;
        new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
        nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle, 0x0);
        if (!streamSound) {
            ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
            samplePosition = -1;
        } else {
            samplePosition = streamSound->getPlaySamplePosition();
            ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
            if (samplePosition >= 0x33980) goto L1A;
        }
        isBeforeLoop = 1;
    L1A:;
        s32 barQuotient = (s32)(((s64)0x4CE5CAAF * (samplePosition - 0x32EDB)) >> 32);
        if (0x442 > samplePosition + (((barQuotient >> 0xD) - (barQuotient >> 0x1F)) * (-0xD51) << 3) - 0x32EDB || isBeforeLoop != 0) {
            mHandle.stop(0x3C);
            mNextSoundId = -1;
            mIsStarted = false;
            sSoundMgr->playBgmNow(sBgmNameBossMediumGanon2ndEvent2);
            mStep++;
        }
    }
}

void Bgm::enterDemoFrameCheck()
{
    if (!sDemoMgr && sSceneMgr->mSceneKind != cSceneKind_Staffroll) {
        mStateMachine.change(0);
        return;
    }
    mSyncStartFrame = sSoundMgr->mFrame;
    mSyncWaitFrames = 0;
}

// In a cutscene the music has to go with the picture: it waits until the scene's frames have caught up with it.
void Bgm::resumeWhenInSync(s32 samplePosition, bool resumesWhenLate)
{
    if (mIsPausedForSync) {
        SceneKind sceneKind = sSceneMgr->mSceneKind;
        DemoMgr* sDemoMgr2 = sDemoMgr;
        s32 isStaffroll = sceneKind == cSceneKind_Staffroll ? 1 : 0;
        if (((s32)sDemoMgr2 | isStaffroll) == 0) {
            mStateMachine.change(0);
        } else {
            SoundMgr* sSoundMgr2 = sSoundMgr;
            u16 sampleRate = mSampleRate;
            s32 sampleFrames = sampleRate * (sSoundMgr2->mFrame - mSyncStartFrame);
            s32 quotient = (s32)((join(0, sampleFrames) + (s64)(s32)(s32)0x88888889 * sampleFrames) >> 32);
            if (samplePosition - ((quotient >> 5) - (quotient >> 0x1F)) > (s32)((u32)(sampleRate * ((s32)0x88888889 & ~((s32)0x88888889 >> 0xD))) >> 0x15 << 1)) {
                if (!resumesWhenLate || mIsPaused || mIsPausedForInterruption || sSoundMgr2->isPlayerPaused()) return;
                s32 waitFrames = mSyncWaitFrames + 1;
                mSyncWaitFrames = waitFrames;
                if (waitFrames != 0xF) return;
            }
        }
        if (!mIsPaused && !mIsPausedForInterruption && !sSoundMgr->isPlayerPaused()) mHandle.resume(0x1E);
        mIsPausedForSync = false;
    }
}

void Bgm::enterBossMediumGanon2nd()
{
    sSoundMgr->prepareBgm(sBgmNameBossMediumGanon2ndEvent2);
}

void Bgm::executeBossMediumGanon2ndEvent()
{
    s32 streamHandle[1];
    s32 samplePosition;
    if (mStep == 1) {
        s32 isNotPlaying = 0;
        new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
        nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle, 0x0);
        if (!streamSound) {
            ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
            samplePosition = -1;
        } else {
            samplePosition = streamSound->getPlaySamplePosition();
            ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
            if (samplePosition >= 0) goto L19;
        }
        isNotPlaying = 1;
    L19:;
        s32 barQuotient = (s32)(((s64)0x4CE5CAAF * (samplePosition + 0xAA5)) >> 32);
        if (0x442 > samplePosition + (((barQuotient >> 0xC) - (barQuotient >> 0x1F)) * (-0xD51) << 2) + 0xAA5 || isNotPlaying != 0) {
            mHandle.stop(0x78);
            mNextSoundId = -1;
            mIsStarted = false;
            sSoundMgr->playBgmNow(sBgmNameBossMediumGanon2ndLast);
            mStep++;
        }
    }
}

void Bgm::enterBossMediumGanon2ndEvent()
{
    sSoundMgr->prepareBgm(sBgmNameBossMediumGanon2ndLast);
}

void Bgm::stop(s32 fadeFrames)
{
    mHandle.stop(fadeFrames);
    mNextSoundId = -1;
    mIsStarted = false;
}

void Bgm::pause(s32 fadeFrames)
{
    if (!mIsPaused) {
        mHandle.pause(fadeFrames);
        mIsPaused = true;
    }
}

bool Bgm::play(nw::snd::SoundActor* soundActor, s32 soundId)
{
    nw::snd::StartInfo startInfo;
    bool isStarted;
    s32 startResult;
    if (soundId != -1) {
        bool wasStarted = mIsStarted;
        mNextSoundId = -1;
        mStartDelay = 0;
        if (wasStarted) {
            bool isPlaying = mHandle.isAttachedSound();
            if (isPlaying) goto L13;
            mIsStarted = false;
        }
        bool isAttached = mHandle.isAttachedSound();
        if (isAttached) {
            nw::snd::internal::BasicSound* sound = mHandle.mSound;
            u32 attachedSoundId = sound ? (s32)sound->mSoundId : -1;
            if ((s32)attachedSoundId == soundId) {
                isStarted = mHandle.isAttachedSound();
                if (!isStarted) return isStarted;
                nw::snd::internal::BasicSound* sound2 = mHandle.mSound;
                if (sound2) sound2->start();
                nw::snd::internal::BasicSound* sound3 = mHandle.mSound;
                onStart(sound3 ? (s32)sound3->mSoundId : -1);
                return mIsStarted;
            }
        }
        if (mStartOffset <= 0) {
            startResult = ((nw::snd::SoundStartable*)soundActor)->startSound(&mHandle, soundId, NULL);
            mStartResult = startResult;
        } else {
            startInfo.mSequenceSoundInfo.mSequenceFile = NULL;
            startInfo.mSequenceSoundInfo.mBankIds[0] = -1;
            startInfo.mSequenceSoundInfo.mStartLabel = NULL;
            startInfo.mSequenceSoundInfo.mBankIds[1] = -1;
            startInfo.mSequenceSoundInfo.mBankIds[2] = -1;
            startInfo.mSequenceSoundInfo.mBankIds[3] = -1;
            startInfo.mStreamFilePath = NULL;
            startInfo.mWaveFile = NULL;
            field<s32>(&startInfo, 0x38) = 0;
            field<u8>(&startInfo, 0x3C) = 0;
            field<s8>(&startInfo, 0x3D) = -1;
            startInfo.mEnableFlags = 1;
            startInfo.mStartOffsetType = 2;
            startInfo.mStopCallback = NULL;
            startInfo.mStartOffset = mStartOffset;
            startResult = ((nw::snd::SoundStartable*)soundActor)->startSound(&mHandle, soundId, &startInfo);
            mStartResult = startResult;
        }
        if ((u8)startResult == 0) {
            setUp(soundId);
            onStart(soundId);
        }
        return mIsStarted;
    }
L13:;
    isStarted = false;
    return isStarted;
}

bool Bgm::prepare(nw::snd::SoundActor* soundActor, const sead::SafeString& name, s32 startOffset)
{
    if (sSoundMgr->isMissing(name)) return false;
    mStartDelay = 0;
    return prepare(soundActor, sSoundMgr->getSoundId(name), startOffset);
}

void Bgm::setSurroundPan(f32 pan)
{
    if (!mIsInterrupting) {
        nw::snd::internal::BasicSound* sound = mHandle.mSound;
        if (sound) sound->setFrontBypass(false);
        nw::snd::internal::BasicSound* sound2 = mHandle.mSound;
        if (sound2) sound2->setSurroundPan(pan);
    }
}

void Bgm::resume(s32 fadeFrames)
{
    if (mIsPaused) {
        bool isPausedForInterruption = mIsPausedForInterruption;
        mIsPaused = false;
        if (!isPausedForInterruption && !mIsPausedForSync) mHandle.resume(fadeFrames);
    }
}

bool Bgm::prepare(nw::snd::SoundActor* soundActor, s32 soundId, s32 startOffset)
{
    nw::snd::StartInfo startInfo;
    s32 newStartResult;
    s32 succeeded;
    if (soundId != -1) {
        bool wasStarted = mIsStarted;
        mNextSoundId = -1;
        if (wasStarted) {
            bool isPlaying = mHandle.isAttachedSound();
            if (isPlaying) goto L57;
            mIsStarted = false;
        }
        bool isAttached = mHandle.isAttachedSound();
        if (isAttached) {
            nw::snd::internal::BasicSound* sound = mHandle.mSound;
            u32 attachedSoundId = sound ? (s32)sound->mSoundId : -1;
            if ((s32)attachedSoundId == soundId) goto L57;
        }
        nw::snd::internal::BasicSound* sound2 = mHandle.mSound;
        if (sound2 && sound2->isPrepared()) {
            mHandle.stop(0);
            mNextSoundId = -1;
            mIsStarted = false;
        }
        if (startOffset <= 0) {
            newStartResult = ((nw::snd::SoundStartable*)soundActor)->prepareSound(&mHandle, soundId, NULL);
            mStartResult = newStartResult;
        } else {
            startInfo.mSequenceSoundInfo.mSequenceFile = NULL;
            startInfo.mSequenceSoundInfo.mStartLabel = NULL;
            startInfo.mSequenceSoundInfo.mBankIds[0] = -1;
            startInfo.mSequenceSoundInfo.mBankIds[2] = -1;
            startInfo.mStreamFilePath = NULL;
            startInfo.mSequenceSoundInfo.mBankIds[3] = -1;
            startInfo.mSequenceSoundInfo.mBankIds[1] = -1;
            field<u8>(&startInfo, 0x3C) = 0;
            field<s8>(&startInfo, 0x3D) = -1;
            startInfo.mEnableFlags = 1;
            startInfo.mStartOffsetType = 2;
            startInfo.mStopCallback = NULL;
            startInfo.mWaveFile = NULL;
            field<s32>(&startInfo, 0x38) = 0;
            startInfo.mStartOffset = startOffset;
            mStartOffset = startOffset;
            newStartResult = ((nw::snd::SoundStartable*)soundActor)->prepareSound(&mHandle, soundId, &startInfo);
            mStartResult = newStartResult;
        }
        if ((u8)newStartResult == 0) setUp(soundId);
        u8 startResult = mStartResult;
        mIsStarted = false;
        if (startResult == 0) {
            succeeded = 1;
            return succeeded;
        }
    }
L57:;
    succeeded = 0;
    return succeeded;
}

void Bgm::setPitch(f32 pitch)
{
    s32 streamHandle[1];
    if (!(pitch <= 0.0f)) {
        new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
        s32 streamSound = field<s32>(streamHandle, 0x0);
        if (streamSound != 0) field<f32>(streamSound, 0xCC) = pitch;
        ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
    }
}

void Bgm::resetSurroundPan()
{
    if (!mIsInterrupting) {
        nw::snd::internal::BasicSound* sound = mHandle.mSound;
        if (sound) sound->setFrontBypass(true);
        nw::snd::internal::BasicSound* sound2 = mHandle.mSound;
        if (sound2) sound2->setSurroundPan(0.0f);
    }
}

void Bgm::executeRace()
{
    if (mStep == 0 && sMiniGameMgr->getProgress() >= 0.75f) {
        setTrackVolume(2, 0x3C, 1.0f);
        mStep++;
    }
}
