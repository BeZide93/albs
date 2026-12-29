#include "Sound/BgmMgrIsStarting.hpp"

#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// In a battle room the music for its end has to have played for two seconds.
bool BgmMgr::isBattleRoomEnded()
{
    s32 flags;
    bool result;
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        if ((u32)(s32)bgm != (u32)end) {
            for (;;) {
                flags = bgm->mFlags;
                if ((flags & 4) == 0) {
                    if ((flags & 8) != 0) break;
                    bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
                    if ((u32)(s32)bgm != (u32)end) continue;
                    return true;
                }
            L21:;
                result = false;
                return result;
            }
            result = bgm->isPlaying(sead::SafeString(sBgmNameBattleRoomFin));
            if (!result) return result;
            if ((u32)bgm->mPlayFrames < 0x78) goto L21;
        }
    }
    return true;
}

bool BgmMgr::isAnyPlayingOrStarting()
{
    if (mPlaying.mCount == 0) {
        if (mPrepared.mCount != 0) {
            s32 offset = mPrepared.mOffset;
            s32 end = (s32)((u8*)this + -offset + 0x34);
            Bgm* bgm = (Bgm*)((u8*)mPrepared.mStartEnd.mNext + -offset);
            while ((u32)(s32)bgm != (u32)end) {
                if (bgm->isStarting()) return true;
                bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
            }
        }
        if (mPreparing.mCount != 0) {
            s32 offset2 = mPreparing.mOffset;
            s32 end2 = (s32)((u8*)this + -offset2 + 0x24);
            Bgm* bgm2 = (Bgm*)((u8*)mPreparing.mStartEnd.mNext + -offset2);
            while ((u32)(s32)bgm2 != (u32)end2) {
                if (bgm2->isStarting()) return true;
                bgm2 = (Bgm*)(field<s32>(bgm2, offset2 + 0x4) - offset2);
            }
        }
        return false;
    }
    return true;
}

bool SoundMgr::isBgmPlayingOrPrepared(const sead::SafeString& name)
{
    return mBgmMgr->isPlayingOrPrepared(name);
}

bool BgmMgr::isPlayingOrPrepared(const sead::SafeString& name)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId == -1 || !isPlaying(soundId)) {
        if (mPrepared.mCount != 0) {
            s32 offset = mPrepared.mOffset;
            s32 end = (s32)((u8*)this + -offset + 0x34);
            s32 bgm = (s32)((u8*)mPrepared.mStartEnd.mNext + -offset);
            while (bgm != end) {
                if (field<u8>(bgm, 0x6A) == 0 && ((Bgm*)bgm)->isPlaying(name) && ((Bgm*)bgm)->isStarting()) return true;
                bgm = field<s32>(bgm, offset + 0x4) - offset;
            }
        }
        if (mPreparing.mCount != 0) {
            s32 offset2 = mPreparing.mOffset;
            s32 end2 = (s32)((u8*)this + -offset2 + 0x24);
            s32 bgm2 = (s32)((u8*)mPreparing.mStartEnd.mNext + -offset2);
            while (bgm2 != end2) {
                if (field<u8>(bgm2, 0x6A) == 0 && ((Bgm*)bgm2)->isPlaying(name) && ((Bgm*)bgm2)->isStarting()) return true;
                bgm2 = field<s32>(bgm2, offset2 + 0x4) - offset2;
            }
        }
        return false;
    }
    return true;
}

bool SoundMgr::isBgmPlayingOrStarting()
{
    return mBgmMgr->isPlayingOrStarting();
}

bool BgmMgr::isPlayingOrStarting()
{
    if (!isPlaying()) {
        if (mPrepared.mCount != 0) {
            s32 offset = mPrepared.mOffset;
            s32 end = (s32)((u8*)this + -offset + 0x34);
            s32 bgm = (s32)((u8*)mPrepared.mStartEnd.mNext + -offset);
            while (bgm != end) {
                if (field<u8>(bgm, 0x6A) == 0 && ((Bgm*)bgm)->isStarting()) return true;
                bgm = field<s32>(bgm, offset + 0x4) - offset;
            }
        }
        if (mPreparing.mCount != 0) {
            s32 offset2 = mPreparing.mOffset;
            s32 end2 = (s32)((u8*)this + -offset2 + 0x24);
            s32 bgm2 = (s32)((u8*)mPreparing.mStartEnd.mNext + -offset2);
            while (bgm2 != end2) {
                if (field<u8>(bgm2, 0x6A) == 0 && ((Bgm*)bgm2)->isStarting()) return true;
                bgm2 = field<s32>(bgm2, offset2 + 0x4) - offset2;
            }
        }
        return false;
    }
    return true;
}
