#include "Sound/BgmBardSong.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBardBase.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/StreamSound.hpp"
#include "Sound/StreamSoundHandleDetach.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void Bgm::executeKinSta()
{

}

void Bgm::executeNormal()
{

}

void Bgm::pauseForInterruption(s32 fadeFrames)
{
    if (!mIsPausedForInterruption) {
        mHandle.pause(fadeFrames);
        mIsPausedForInterruption = true;
    }
}

void Bgm::executeBardSong()
{
    s32 streamHandle5[1];
    s32 streamHandle4[1];
    s32 streamHandle3[1];
    s32 streamHandle2[1];
    s32 panHandle2[1];
    s32 bardHandle[24];
    s32 luteHandle[24];
    s32 streamHandle[1];
    s32 panHandle[1];
    s32 bardTracks;
    f32 bardSurroundPan;
    nw::snd::internal::StreamSound* streamSound2;
    s32 luteTracks;
    f32 luteSurroundPan;
    nw::snd::internal::StreamSound* streamSound5;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** luteEntry = sActorMgr2->findNextActor(cActorId_NpcBardLute, sActorMgr2->mTable.mActors);
    ActorMgr* sActorMgr3 = sActorMgr;
    ActorBase** bardEntry = sActorMgr3->findNextActor(cActorId_NpcBard, sActorMgr3->mTable.mActors);
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (end != luteEntry && end != bardEntry) {
        ActorBase* lute = *luteEntry;
        ActorBase* bardBase = *bardEntry;
        Actor* bard = sead::DynamicCast<Actor>(bardBase);
        EventMgr* sEventMgr2 = sEventMgr;
        if (sEventMgr2) {
            u16 trackMask = mTrackMask;
            if (!sEventMgr2->mCurrent) {
                if ((trackMask & 2) != 0) {
                    new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
                    setTrackVolume(2, 0x3C, 1.0f);
                    mTrackMask = 1;
                    ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
                }
            } else if ((trackMask & 1) != 0) {
                if (sEventMgr2->isActorActive(lute) || sEventMgr2->isActorActive(bard)) setTrackVolume(2, 0xF, 0.0f);
                mTrackMask = 2;
            }
        }
        new (((SoundHandle*)bardHandle)) SoundHandle();
        new (((SoundHandle*)luteHandle)) SoundHandle();
        bard->playSE2(sead::SafeString("SE_NPC_CALC_3D_POS"), ((SoundHandle*)bardHandle));
        ((Actor*)lute)->playSE2(sead::SafeString("SE_NPC_CALC_3D_POS"), ((SoundHandle*)luteHandle));
        if (!((SoundHandle*)bardHandle)->isAttached()) {
            bardSurroundPan = 0.0f;
            new (streamHandle2) nw::snd::StreamSoundHandle(&mHandle);
            nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle2, 0x0);
            if (streamSound) streamSound->setTrackPan(2, bardSurroundPan);
            ((nw::snd::StreamSoundHandle*)streamHandle2)->detachSound();
            bardTracks = 2;
            new (streamHandle3) nw::snd::StreamSoundHandle(&mHandle);
            streamSound2 = (nw::snd::internal::StreamSound*)field<s32>(streamHandle3, 0x0);
            if (!streamSound2) goto LA9;
        } else {
            nw::snd::SoundAmbientParam* bardParam = ((SoundHandle*)bardHandle)->getAmbientParam();
            f32 bardPan = bardParam->mPan;
            new (panHandle) nw::snd::StreamSoundHandle(&mHandle);
            nw::snd::internal::StreamSound* streamSound3 = (nw::snd::internal::StreamSound*)field<s32>(panHandle, 0x0);
            if (streamSound3) streamSound3->setTrackPan(2, bardPan);
            ((nw::snd::StreamSoundHandle*)panHandle)->detachSound();
            bardTracks = 2;
            bardSurroundPan = bardParam->mSurroundPan;
            new (streamHandle3) nw::snd::StreamSoundHandle(&mHandle);
            streamSound2 = (nw::snd::internal::StreamSound*)field<s32>(streamHandle3, 0x0);
            if (!streamSound2) goto LA9;
        }
        streamSound2->setTrackSurroundPan(bardTracks, bardSurroundPan);
    LA9:;
        ((nw::snd::StreamSoundHandle*)streamHandle3)->detachSound();
        if (!((SoundHandle*)luteHandle)->isAttached()) {
            new (streamHandle4) nw::snd::StreamSoundHandle(&mHandle);
            nw::snd::internal::StreamSound* streamSound4 = (nw::snd::internal::StreamSound*)field<s32>(streamHandle4, 0x0);
            if (streamSound4) streamSound4->setTrackPan(1, 0.0f);
            ((nw::snd::StreamSoundHandle*)streamHandle4)->detachSound();
            luteSurroundPan = 0.0f;
            luteTracks = 1;
            new (streamHandle5) nw::snd::StreamSoundHandle(&mHandle);
            streamSound5 = (nw::snd::internal::StreamSound*)field<s32>(streamHandle5, 0x0);
            if (!streamSound5) goto LE2;
        } else {
            nw::snd::SoundAmbientParam* luteParam = ((SoundHandle*)luteHandle)->getAmbientParam();
            f32 lutePan = luteParam->mPan;
            new (panHandle2) nw::snd::StreamSoundHandle(&mHandle);
            nw::snd::internal::StreamSound* streamSound6 = (nw::snd::internal::StreamSound*)field<s32>(panHandle2, 0x0);
            if (streamSound6) streamSound6->setTrackPan(1, lutePan);
            ((nw::snd::StreamSoundHandle*)panHandle2)->detachSound();
            luteTracks = 1;
            luteSurroundPan = luteParam->mSurroundPan;
            new (streamHandle5) nw::snd::StreamSoundHandle(&mHandle);
            streamSound5 = (nw::snd::internal::StreamSound*)field<s32>(streamHandle5, 0x0);
            if (!streamSound5) goto LE2;
        }
        streamSound5->setTrackSurroundPan(luteTracks, luteSurroundPan);
    LE2:;
        ((nw::snd::StreamSoundHandle*)streamHandle5)->detachSound();
        ((SoundHandle*)luteHandle)->SoundHandle::~SoundHandle();
        ((SoundHandle*)bardHandle)->SoundHandle::~SoundHandle();
    }
}

void Bgm::enterRace()
{
    MiniGameMgr* sMiniGameMgr2 = sMiniGameMgr;
    if (sMiniGameMgr2 && sMiniGameMgr2->getProgress() >= 0.75f) {
        s32 step = mStep;
        mTrackMask = 3;
        mStep = step + 1;
    }
}
