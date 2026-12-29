#include "Library/OffsetListConstruct.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

Bgm* BgmMgr::playNow(const sead::SafeString& name)
{
    bool canStart;
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) {
        canStart = false;
    } else {
        canStart = mCanStart;
        if (canStart) return playNow(soundId, false);
    }
    return (Bgm*)canStart;
}

// The flag 0x10000 is all music; a sound id of -1 is any.
bool BgmMgr::stop(s32 flags, s32 soundId, s32 fadeFrames, bool isInterruptionKept)
{
    sead::OffsetListHead* offsetListHead;
    bool isStarting;
    s32 isAnySound = soundId == -1 ? 1 : 0;
    s32 isStopped = 0;
    s32 wasBattleRoom = 0;
    s32 isAllMusic = (u32)(flags & 0x10000) >> 16;
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 end = (s32)((u8*)this + -offset + 0x14);
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 next = field<s32>(bgm, offset + 0x4);
        while ((u32)(s32)bgm != (u32)end) {
            if ((isAnySound != 0 || bgm->isPlaying(soundId)) && (isAllMusic != 0 || (bgm->mFlags & flags) != 0) && (!bgm->mIsInterrupting || !isInterruptionKept)) {
                if ((bgm->mFlags & 4) != 0) wasBattleRoom = 1;
                bgm->stop(fadeFrames);
                ((sead::ListNode*)((u8*)bgm + mPlaying.mOffset))->erase();
                mPlaying.mCount--;
                if (fadeFrames != 0) {
                    offsetListHead = &mStopping;
                } else {
                    bgm->reset();
                    offsetListHead = &mFree;
                }
                offsetListHead->mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + offsetListHead->mOffset));
                offsetListHead->mCount++;
                isStopped = 1;
            }
            bgm = (Bgm*)(next - offset);
            next = field<s32>(next, 0x4);
        }
    }
    if (mPreparing.mCount != 0) {
        s32 offset2 = mPreparing.mOffset;
        Bgm* preparingBgm = (Bgm*)((u8*)mPreparing.mStartEnd.mNext + -offset2);
        s32 preparingEnd = (s32)((u8*)this + -offset2 + 0x24);
        s32 nextPreparing = field<s32>(preparingBgm, offset2 + 0x4);
        while ((u32)(s32)preparingBgm != (u32)preparingEnd) {
            isStarting = preparingBgm->isStarting();
            if (isStarting && (isAnySound != 0 || preparingBgm->isPlaying(soundId)) && (isAllMusic != 0 || (preparingBgm->mFlags & flags) != 0) && (!preparingBgm->mIsInterrupting || !isInterruptionKept)) {
                if ((preparingBgm->mFlags & 4) != 0) wasBattleRoom = 1;
                preparingBgm->stop(0);
                preparingBgm->reset();
                ((sead::ListNode*)((u8*)preparingBgm + mPreparing.mOffset))->erase();
                mPreparing.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)preparingBgm + mFree.mOffset));
                isStopped = 1;
                mFree.mCount++;
            }
            preparingBgm = (Bgm*)(nextPreparing - offset2);
            nextPreparing = field<s32>(nextPreparing, 0x4);
        }
    }
    if (mPrepared.mCount != 0) {
        s32 offset3 = mPrepared.mOffset;
        Bgm* preparedBgm = (Bgm*)((u8*)mPrepared.mStartEnd.mNext + -offset3);
        s32 preparedEnd = (s32)((u8*)this + -offset3 + 0x34);
        s32 nextPrepared = field<s32>(preparedBgm, offset3 + 0x4);
        while ((u32)(s32)preparedBgm != (u32)preparedEnd) {
            bool isPreparedStarting = preparedBgm->isStarting();
            if (isPreparedStarting && (isAnySound != 0 || preparedBgm->isPlaying(soundId)) && (isAllMusic != 0 || (preparedBgm->mFlags & flags) != 0) && (!preparedBgm->mIsInterrupting || !isInterruptionKept)) {
                if ((preparedBgm->mFlags & 4) != 0) wasBattleRoom = 1;
                preparedBgm->stop(0);
                preparedBgm->reset();
                ((sead::ListNode*)((u8*)preparedBgm + mPrepared.mOffset))->erase();
                mPrepared.mCount--;
                mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)preparedBgm + mFree.mOffset));
                isStopped = 1;
                mFree.mCount++;
            }
            preparedBgm = (Bgm*)(nextPrepared - offset3);
            nextPrepared = field<s32>(nextPrepared, 0x4);
        }
    }
    if (wasBattleRoom != 0 && (flags & 4) == 0) {
        cancelPrepared(8);
        mBattleRoomEndTimer = 0;
        mFlags &= ~0x60;
    }
    return isStopped;
}

void SoundMgr::prepareBgm(const sead::SafeString& name)
{
    mBgmMgr->prepare(name);
}

Bgm* BgmMgr::prepare(const sead::SafeString& name)
{
    Bgm* result;
    s32 soundId = sSoundMgr->getSoundId(name);
    Bgm* bgm = NULL;
    if (soundId != -1) {
        result = findPrepared(soundId);
        bgm = result;
        if (bgm) return result;
    }
    s32 soundId2_ = sSoundMgr->getSoundId(name);
    if (soundId2_ != -1) {
        result = findPreparing(soundId2_);
        bgm = result;
        if (bgm) return result;
    }
    if (mFree.mCount != 0) {
        s32 offset = mFree.mOffset;
        sead::ListNode* next = mFree.mStartEnd.mNext;
        bgm = (Bgm*)((u8*)next + -offset);
        if ((u32)(s32)next != (u32)offset) {
            if (mPreparing.mCount != 0 || (mPlaying.mCount != 0 && mStopping.mCount != 0)) {
                bgm->setNext(name, 0);
                ((sead::ListNode*)((u8*)bgm + mFree.mOffset))->erase();
                mFree.mCount--;
                mPreparing.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mPreparing.mOffset));
                mPreparing.mCount++;
            } else if (bgm->prepare(&mSoundActor, name, 0)) {
                ((sead::ListNode*)((u8*)bgm + mFree.mOffset))->erase();
                mFree.mCount--;
                mPreparing.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mPreparing.mOffset));
                mPreparing.mCount++;
            }
        }
    }
    result = bgm;
    return result;
}

void SoundMgr::stopBgm(s32 fadeFrames)
{
    mBgmMgr->stop(fadeFrames);
}

void BgmMgr::stop(s32 fadeFrames)
{
    stop(0x10000, -1, fadeFrames, true);
}

void BgmMgr::resumeAll(s32 fadeFrames)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        while ((u32)(s32)bgm != (u32)end) {
            bgm->resume(fadeFrames);
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
}
