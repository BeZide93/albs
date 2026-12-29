#include "Sound/BgmMgrEvents.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sBgmNameBossMediumGanon2nd;
extern const char* sBgmNameBossMediumGanon2ndEvent;

// The music wavers more and more and dies down while the player goes into a fissure.
void BgmMgr::updateFissureBgm(s32 frame)
{
    f32 volume = 1.0f;
    f32 x2 = (f32)(frame * frame) * 0.00001f;
    if (x2 > 4.0f) x2 = 4.0f;
    s32 phase = frame * frame * 0x3D090;
    f32* sinCos = &sSinCosTable[((u32)phase >> 0x18) * 4];
    f32 wave = *sinCos + sinCos[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f);
    f32 newPitch = !(wave < 0.0f) ? volume + wave * x2 : volume - wave * wave * x2 * 0.5f;
    if (newPitch < 0.5f) {
        newPitch = 0.5f;
    } else if (newPitch > 4.0f) {
        newPitch = 4.0f;
    }
    f32 pitch = newPitch;
    if (frame >= 0x78) {
        volume = volume - (f32)(frame - 0x78) * 0.005f;
        if (volume < 0.0f) volume = 0.0f;
    }
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 end = (s32)((u8*)this + -offset + 0x14);
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        while ((u32)(s32)bgm != (u32)end) {
            bool isAttached = bgm->mHandle.isAttachedSound();
            if (isAttached) {
                bgm->setVolume(0, volume);
                bgm->setPitch(pitch);
            }
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
    sead::OffsetListHead* offsetListHead = &mStopping;
    if (mStopping.mCount != 0) {
        s32 stoppingOffset = offsetListHead->mOffset;
        s32 stoppingEnd = (s32)((u8*)offsetListHead + -stoppingOffset);
        Bgm* stoppingBgm = (Bgm*)((u8*)offsetListHead->mStartEnd.mNext + -stoppingOffset);
        while ((u32)(s32)stoppingBgm != (u32)stoppingEnd) {
            bool isAttached2 = stoppingBgm->mHandle.isAttachedSound();
            if (isAttached2) stoppingBgm->setPitch(pitch);
            offsetListHead = (sead::OffsetListHead*)field<s32>(stoppingBgm, stoppingOffset + 0x4);
            stoppingBgm = (Bgm*)((u8*)offsetListHead + -stoppingOffset);
        }
    }
}

void BgmMgr::startAfterBattleRoom()
{
    s32 soundId;
    s32 isInterrupting;
    if (mPrepared.mCount != 0) {
        s32 offset = mPrepared.mOffset;
        s32 prepared = (s32)((u8*)mPrepared.mStartEnd.mNext + -offset);
        s32 preparedEnd = (s32)((u8*)this + -offset + 0x34);
        if (prepared != preparedEnd) {
            while ((field<s32>(prepared, 0x38) & 8) == 0) {
                prepared = field<s32>(prepared, offset + 0x4) - offset;
                if (prepared == preparedEnd) goto L1D;
            }
            s32 preparedSound = field<s32>(prepared, 0xC);
            bool canStart2 = mCanStart;
            soundId = preparedSound != 0 ? field<s32>(preparedSound, 0xAC) : -1;
            isInterrupting = 0;
            if (!canStart2) return;
            goto L32;
        }
    }
L1D:;
    if (mPreparing.mCount != 0) {
        s32 offset2 = mPreparing.mOffset;
        s32 preparing = (s32)((u8*)mPreparing.mStartEnd.mNext + -offset2);
        s32 preparingEnd = (s32)((u8*)this + -offset2 + 0x24);
        if (preparing != preparingEnd) {
            while ((field<s32>(preparing, 0x38) & 8) == 0) {
                preparing = field<s32>(preparing, offset2 + 0x4) - offset2;
                if (preparing == preparingEnd) return;
            }
            s32 preparingSound = field<s32>(preparing, 0xC);
            bool canStart = mCanStart;
            soundId = preparingSound != 0 ? field<s32>(preparingSound, 0xAC) : -1;
            isInterrupting = 0;
            if (canStart) goto L32;
        }
    }
    return;
L32:;
    playNow(soundId, isInterrupting);
}

void SoundMgr::addBgmFlag100(const sead::SafeString& name)
{
    mBgmMgr->addFlag100(name);
}

// Nothing is known that asks for the flag 0x100.
void BgmMgr::addFlag100(const sead::SafeString& name)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId != -1) {
        for (s32 i = 0; i <= 2; i++) {
            s32 v = (s32)((u8*)this + safeIndex(i, 5) * 16 + 0x14);
            if (field<s32>(v, 0x8) != 0) {
                s32 v2 = (s32)((u8*)this + safeIndex(i, 5) * 16 + 0x14);
                s32 offset = field<s32>(v2, 0xC);
                s32 v4 = (s32)((u8*)this + safeIndex(i, 5) * 16 + 0x14);
                Bgm* bgm = (Bgm*)(field<s32>(v2, 0x4) - offset);
                s32 end = v4 - field<s32>(v4, 0xC);
                while ((u32)(s32)bgm != (u32)end) {
                    bool v6 = bgm->isPlaying(soundId);
                    if (v6) bgm->mFlags |= 0x100;
                    bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
                }
            }
        }
    }
}

void BgmMgr::startMediumGanon2ndEventNextStep()
{
    if (mPlaying.mCount == 0) return;
    s32 offset = mPlaying.mOffset;
    Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
    s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
    if ((u32)(s32)bgm != (u32)end) {
        while (!bgm->isPlaying(sead::SafeString(sBgmNameBossMediumGanon2ndEvent))) {
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
            if ((u32)(s32)bgm == (u32)end) return;
        }
        bgm->mStep++;
    }
}

void BgmMgr::changeMediumGanon2ndEventTrack()
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -offset + 0x14);
        while ((u32)(s32)bgm != (u32)end) {
            if (bgm->isPlaying(sead::SafeString(sBgmNameBossMediumGanon2ndEvent))) {
                bgm->setTrackVolume(1, 0x78, 0.0f);
                bgm->setTrackVolume(2, 0x78, 1.0f);
                break;
            }
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
}

void BgmMgr::startMediumGanon2ndNextStep()
{
    if (mPlaying.mCount == 0) return;
    s32 offset = mPlaying.mOffset;
    Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
    s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
    if ((u32)(s32)bgm != (u32)end) {
        while (!bgm->isPlaying(sead::SafeString(sBgmNameBossMediumGanon2nd))) {
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
            if ((u32)(s32)bgm == (u32)end) return;
        }
        bgm->mStep++;
    }
}

void SoundMgr::keepBgmVolumeInTalk()
{
    mBgmMgr->keepVolumeInTalk();
}

// They also get the flag 0x200.
void BgmMgr::keepVolumeInTalk()
{
    for (s32 i = 0; i <= 2; i++) {
        s32 v = (s32)((u8*)this + safeIndex(i, 5) * 16 + 0x14);
        if (field<s32>(v, 0x8) != 0) {
            s32 v2 = (s32)((u8*)this + safeIndex(i, 5) * 16 + 0x14);
            s32 v3 = (s32)((u8*)this + safeIndex(i, 5) * 16 + 0x14);
            s32 v4 = field<s32>(v2, 0xC);
            s32 bgm = field<s32>(v2, 0x4) - v4;
            s32 end = v3 - field<s32>(v3, 0xC);
            while (bgm != end) {
                field<s32>(bgm, 0x38) |= 0x200;
                field<u8>(bgm, 0x6C) = 1;
                bgm = field<s32>(bgm, v4 + 0x4) - v4;
            }
        }
    }
}
