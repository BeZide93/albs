#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// The music of the field goes on more quietly inside a house.
void BgmMgr::startIndoorVolume(s32 frames)
{
    ((u32)mVolumeNodes.mPtrNum > 2 ? (Fader*)mVolumeNodes.unsafeAt(2) : NULL)->set(frames, 0.4f);
}

Bgm* BgmMgr::playNow(s32 soundId, bool isInterrupting)
{
    sead::OffsetListHead* list;
    if (!isInterrupting) {
        if (isPlaying(soundId)) return NULL;
    } else if (isInterruptedBy(soundId)) {
        stopPlaying(soundId, 0xA, true);
    }
    Bgm* bgm = findPrepared(soundId);
    if (bgm) {
        list = &mPrepared;
    } else {
        bgm = findPreparing(soundId);
        if (bgm) {
            list = &mPreparing;
        } else {
            if (mFree.mCount == 0) return NULL;
            sead::ListNode* next = mFree.mStartEnd.mNext;
            s32 offset = mFree.mOffset;
            bgm = (Bgm*)((u8*)next + -offset);
            if ((u32)(s32)next == (u32)offset) return NULL;
            list = &mFree;
        }
    }
    ((sead::ListNode*)((u8*)bgm + list->mOffset))->erase();
    list->mCount--;
    if (isInterrupting) bgm->mIsInterrupting = true;
    if (bgm->play(&mSoundActor, soundId)) {
        mPlaying.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mPlaying.mOffset));
        mPlaying.mCount++;
        PlayerMgr* playerMgr = sPlayerMgr;
        if (playerMgr && playerMgr->isPlayerScaled()) bgm->setSurroundPan(0.25f);
        return bgm;
    }
    bgm->reset();
    mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)bgm + mFree.mOffset));
    mFree.mCount++;
    return NULL;
}

void BgmMgr::executeNormal()
{

}

void SoundMgr::stopSpecialBgm()
{
    mBgmMgr->stopInterrupted(16, 0xF);
}

void BgmMgr::stopInterrupted(s32 flags, s32 fadeFrames)
{
    stop(flags, -1, fadeFrames, true);
}
