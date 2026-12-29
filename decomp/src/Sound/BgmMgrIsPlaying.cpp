#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

bool BgmMgr::isPlaying(s32 soundId)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 bgm = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        if (bgm != end) {
            while (field<u8>(bgm, 0x6A) != 0 || !((Bgm*)bgm)->isPlaying(soundId)) {
                bgm = field<s32>(bgm, offset + 0x4) - offset;
                if (bgm == end) return false;
            }
            return true;
        }
    }
    return false;
}

bool SoundMgr::isBgmPlaying()
{
    return mBgmMgr->isPlaying();
}

bool BgmMgr::isPlaying()
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 bgm = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        if (bgm != end) {
            while (field<u8>(bgm, 0x6A) != 0) {
                bgm = field<s32>(bgm, offset + 0x4) - offset;
                if (bgm == end) return false;
            }
            return true;
        }
    }
    return false;
}

bool SoundMgr::isBgmPlayingAnyOf(s32 flags)
{
    return mBgmMgr->isPlayingAnyOf(flags);
}

bool BgmMgr::isPlayingAnyOf(s32 flags)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 bgm = (s32)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        if (bgm != end) {
            while ((field<s32>(bgm, 0x38) & flags) == 0) {
                bgm = field<s32>(bgm, offset + 0x4) - offset;
                if (bgm == end) return false;
            }
            return true;
        }
    }
    return false;
}
