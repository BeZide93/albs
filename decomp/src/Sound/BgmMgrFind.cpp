#include "Sound/BgmMgrFind.hpp"

#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BgmMgr::isInterrupted()
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 bgm = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        if (bgm != end) {
            while (field<u8>(bgm, 0x6A) == 0) {
                bgm = field<s32>(bgm, offset + 0x4) - offset;
                if (bgm == end) return false;
            }
            return true;
        }
    }
    return false;
}

Bgm* BgmMgr::findPrepared(s32 soundId)
{
    if (mPrepared.mCount != 0) {
        s32 offset = mPrepared.mOffset;
        s32 end = (s32)((u8*)this + -offset + 0x34);
        Bgm* bgm = (Bgm*)((u8*)mPrepared.mStartEnd.mNext + -offset);
        if ((u32)(s32)bgm != (u32)end) {
            while (!bgm->isPlaying(soundId)) {
                bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
                if ((u32)(s32)bgm == (u32)end) return NULL;
            }
            return bgm;
        }
    }
    return NULL;
}

Bgm* BgmMgr::findPreparing(s32 soundId)
{
    if (mPreparing.mCount != 0) {
        s32 offset = mPreparing.mOffset;
        s32 end = (s32)((u8*)this + -offset + 0x24);
        Bgm* bgm = (Bgm*)((u8*)mPreparing.mStartEnd.mNext + -offset);
        if ((u32)(s32)bgm != (u32)end) {
            while (!bgm->isPlaying(soundId)) {
                s32 nextSoundId = bgm->mNextSoundId;
                if (nextSoundId != -1 && nextSoundId == soundId) break;
                bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
                if ((u32)(s32)bgm == (u32)end) return NULL;
            }
            return bgm;
        }
    }
    return NULL;
}

bool BgmMgr::isPlayingNameWith(const sead::SafeString& part)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -offset + 0x14);
        if ((u32)(s32)bgm != (u32)end) {
            while (!bgm->isPlayingNameWith(part)) {
                bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
                if ((u32)(s32)bgm == (u32)end) return false;
            }
            return true;
        }
    }
    return false;
}
