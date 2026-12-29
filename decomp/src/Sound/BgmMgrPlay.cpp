#include "Sound/BgmMgrPlay.hpp"

#include "Library/OffsetListConstruct.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

Bgm* BgmMgr::play(const sead::SafeString& name, s32 delay, bool waitsForInterruption, bool waitsForEvent)
{
    bool canStart = mCanStart;
    if (canStart) {
        if ((delay | waitsForInterruption | waitsForEvent) != 0) {
            Bgm* bgm = prepare(name);
            if (bgm) {
                if (waitsForInterruption && !bgm->mIsStarted) bgm->mWaitsForInterruption = true;
                if (waitsForEvent && !bgm->mIsStarted) bgm->mWaitsForEvent = true;
                bgm->start(delay);
            }
            return bgm;
        }
        s32 soundId = sSoundMgr->getSoundId(name);
        if (soundId != -1 && mCanStart) return playNow(soundId, false);
    }
    return NULL;
}

void SoundMgr::interruptBgm(const sead::SafeString& name)
{
    mBgmMgr->interrupt(name);
}

void BgmMgr::interrupt(const sead::SafeString& name)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1) {
        mFlags |= 16;
        return;
    }
    interrupt(soundId);
}

void BgmMgr::freeWaiting()
{
    if (mPreparing.mCount != 0) {
        s32 offset = mPreparing.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPreparing.mStartEnd.mNext + -offset);
        s32 preparingEnd = (s32)((u8*)this + -offset + 0x24);
        s32 nextNode = field<s32>(bgm, offset + 0x4);
        while ((u32)(s32)bgm != (u32)preparingEnd) {
            bgm->stop(0);
            bgm->reset();
            ((sead::ListNode*)((u8*)bgm + mPreparing.mOffset))->erase();
            mPreparing.mCount--;
            mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mFree.mOffset));
            bgm = (Bgm*)(nextNode - offset);
            mFree.mCount++;
            nextNode = field<s32>(nextNode, 0x4);
        }
    }
    sead::OffsetListHead* preparedList = &mPrepared;
    if (mPrepared.mCount != 0) {
        s32 preparedOffset = preparedList->mOffset;
        Bgm* preparedBgm = (Bgm*)((u8*)preparedList->mStartEnd.mNext + -preparedOffset);
        s32 preparedEnd = (s32)((u8*)preparedList + -preparedOffset);
        s32 nextPreparedNode = field<s32>(preparedBgm, preparedOffset + 0x4);
        while ((u32)(s32)preparedBgm != (u32)preparedEnd) {
            preparedBgm->stop(0);
            preparedBgm->reset();
            ((sead::ListNode*)((u8*)preparedBgm + mPrepared.mOffset))->erase();
            mPrepared.mCount--;
            mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)preparedBgm + mFree.mOffset));
            preparedBgm = (Bgm*)(nextPreparedNode - preparedOffset);
            preparedList = (sead::OffsetListHead*)(mFree.mCount + 1);
            mFree.mCount = (s32)preparedList;
            nextPreparedNode = field<s32>(nextPreparedNode, 0x4);
        }
    }
}
