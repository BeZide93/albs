#include "Library/OffsetListConstruct.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BgmMgrBattleRoom.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void func_00408920();

void BgmMgr::endDoorBattle()
{
    nw::snd::StreamSoundInfo streamInfo;
    u32 soundId;
    u32 flags = mFlags;
    if ((s32)(flags << 0x1A) < 0) {
        if (!isPlaying()) {
            sSoundMgr->playLocationBgm_004EB908(0x1E, true);
        } else {
            resumeAll(0x78);
            if ((s32)(mFlags & 64) == 0) {
                if (isPlayingNameWith(sBgmNameDungeonGanonPlain)) {
                    stop(0x10000, -1, 0, false);
                    sSoundMgr->playLocationBgm_004EB908(0x3C, false);
                }
            } else if (mPlaying.mCount != 0) {
                s32 offset = mPlaying.mOffset;
                s32 end = (s32)((u8*)this + -offset + 0x14);
                Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
                while ((u32)(s32)bgm != (u32)end) {
                    streamInfo.mAllocTrackFlags = 0;
                    streamInfo.mAllocChannelCount = 0;
                    __aeabi_vec_ctor_nocookie_nodtor((u8*)&streamInfo + 0x4, (void*)&func_00408920, 0xD, 4);
                    streamInfo.mPitch = 1.0f;
                    streamInfo.mMainSend = 0x7F;
                    streamInfo.mStreamType = 0;
                    field<u16>(&streamInfo, 0x3D) = 0;
                    nw::snd::internal::BasicSound* sound = bgm->mHandle.mSound;
                    if (sound) soundId = sound->mSoundId;
                    SoundMgr* soundMgr = sSoundMgr;
                    if (!sound) soundId = -1;
                    if (soundMgr->readStreamSoundInfo(soundId, &streamInfo) && (streamInfo.mAllocTrackFlags & 2) != 0) {
                        bgm->setTrackVolume(1, 0x1E, 1.0f);
                        bgm->setTrackVolume(2, 0x1E, 0.0f);
                    }
                    bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
                }
            }
        }
        mFlags &= ~0x60;
    }
}

void BgmMgr::stopPlaying(s32 soundId, s32 fadeFrames, bool isOnlyInterruption)
{
    sead::OffsetListHead* list;
    s32 count = mPlaying.mCount;
    s32 isAnySound = soundId == -1 ? 1 : 0;
    if (count != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 nextNode = field<s32>(bgm, offset + 0x4);
        s32 end = (s32)((u8*)this + -offset + 0x14);
        while ((u32)(s32)bgm != (u32)end) {
            if ((isAnySound != 0 || bgm->isPlaying(soundId)) && (bgm->mIsInterrupting || !isOnlyInterruption)) {
                bgm->stop(fadeFrames);
                ((sead::ListNode*)((u8*)bgm + mPlaying.mOffset))->erase();
                mPlaying.mCount--;
                if (fadeFrames != 0) {
                    list = &mStopping;
                } else {
                    bgm->reset();
                    list = &mFree;
                }
                list->mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + list->mOffset));
                list->mCount++;
            }
            bgm = (Bgm*)(nextNode - offset);
            nextNode = field<s32>(nextNode, 0x4);
        }
    }
}

void BgmMgr::cancelPrepared(s32 flags)
{
    if (mPreparing.mCount != 0) {
        s32 offset = mPreparing.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPreparing.mStartEnd.mNext + -offset);
        s32 preparingEnd = (s32)((u8*)this + -offset + 0x24);
        s32 nextNode = field<s32>(bgm, offset + 0x4);
        while ((u32)(s32)bgm != (u32)preparingEnd) {
            if ((bgm->mFlags & flags) != 0) {
                bgm->stop(0);
                bgm->reset();
                ((sead::ListNode*)((u8*)bgm + mPreparing.mOffset))->erase();
                mPreparing.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mFree.mOffset));
                mFree.mCount++;
            }
            bgm = (Bgm*)(nextNode - offset);
            nextNode = field<s32>(nextNode, 0x4);
        }
    }
    sead::OffsetListHead* flags2 = &mPrepared;
    if (mPrepared.mCount != 0) {
        s32 preparedOffset = flags2->mOffset;
        Bgm* preparedBgm = (Bgm*)((u8*)flags2->mStartEnd.mNext + -preparedOffset);
        s32 preparedEnd = (s32)((u8*)flags2 + -preparedOffset);
        s32 nextPreparedNode = field<s32>(preparedBgm, preparedOffset + 0x4);
        while ((u32)(s32)preparedBgm != (u32)preparedEnd) {
            flags2 = (sead::OffsetListHead*)preparedBgm->mFlags;
            if (((s32)flags2 & flags) != 0) {
                preparedBgm->stop(0);
                preparedBgm->reset();
                ((sead::ListNode*)((u8*)preparedBgm + mPrepared.mOffset))->erase();
                mPrepared.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)preparedBgm + mFree.mOffset));
                flags2 = (sead::OffsetListHead*)(mFree.mCount + 1);
                mFree.mCount = (s32)flags2;
            }
            preparedBgm = (Bgm*)(nextPreparedNode - preparedOffset);
            nextPreparedNode = field<s32>(nextPreparedNode, 0x4);
        }
    }
}

void SoundMgr::pauseBgmForFanfare()
{
    mBgmMgr->pauseForFanfare();
}

void BgmMgr::pauseForFanfare()
{
    u32 flags = mFlags;
    if ((s32)(flags & 8) != 0 || (s32)(flags & 16) != 0) return;
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 end = (s32)((u8*)this + -offset + 0x14);
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        while ((u32)(s32)bgm != (u32)end) {
            if (!bgm->mIsInterrupting) bgm->pauseForInterruption(0x3C);
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
    mFlags |= 8;
    sSoundMgr->setStageSoundVolume(0x3C, 0.0f);
}
