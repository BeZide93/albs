#include "Sound/BgmTracks.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/StreamSound.hpp"
#include "Sound/StreamSoundHandleDetach.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Bgm::setNext(const sead::SafeString& name, s32 startOffset)
{
    u32 r9;
    if (mHandle.isAttachedSound()) {
        nw::snd::internal::BasicSound* sound = mHandle.mSound;
        if (sound) r9 = sound->mSoundId;
        SoundMgr* sSoundMgr2 = sSoundMgr;
        if (!sound) r9 = -1;
        if ((s32)r9 == sSoundMgr2->getSoundId(name)) {
            mNextSoundId = -1;
            return;
        }
    }
    mNextSoundId = sSoundMgr->getSoundId(name);
    mStartOffset = startOffset;
    mIsStarted = false;
}

void Bgm::setTrackVolume(s32 trackMask, s32 frames, f32 volume)
{
    s32 streamHandle[1];
    new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
    nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle, 0x0);
    if (streamSound) streamSound->setTrackVolume(trackMask, frames, volume);
    ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
}

void Bgm::executeEventZora()
{
    s32 streamHandle[1];
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) {
        u16 trackMask = mTrackMask;
        if (!sEventMgr2->mCurrent) {
            if ((trackMask & 2) != 0) {
                new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
                setTrackVolume(1, 0xF, 1.0f);
                setTrackVolume(2, 0xF, 0.0f);
                mTrackMask = 1;
                mKeepsVolumeInTalk = false;
                ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
            }
        } else if ((trackMask & 1) != 0) {
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** zoraQueen = sActorMgr2->findNextActor(cActorId_NpcZoraQueenBig, sActorMgr2->mTable.mActors);
            if (sActorMgr->mTable.mEnd != zoraQueen && sEventMgr2->isActorActive(*zoraQueen)) {
                setTrackVolume(1, 0xF, 0.0f);
                setTrackVolume(2, 0xF, 1.0f);
                mKeepsVolumeInTalk = true;
            }
            mTrackMask = 2;
        }
    }
}

void Bgm::resumeAfterInterruption(s32 fadeFrames)
{
    if (mIsPausedForInterruption) {
        bool isPaused = mIsPaused;
        mIsPausedForInterruption = false;
        if (!isPaused && !mIsPausedForSync) mHandle.resume(fadeFrames);
    }
}
