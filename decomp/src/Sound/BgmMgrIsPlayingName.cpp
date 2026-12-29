#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool SoundMgr::isBgmPlaying(const sead::SafeString& name)
{
    return mBgmMgr->isPlaying(name);
}

bool BgmMgr::isPlaying(const sead::SafeString& name)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -offset + 0x14);
        if ((u32)(s32)bgm != (u32)end) {
            while (!bgm->isPlaying(name)) {
                bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
                if ((u32)(s32)bgm == (u32)end) return false;
            }
            return true;
        }
    }
    return false;
}

bool BgmMgr::isAnyPlaying()
{
    s32 count = mPlaying.mCount;
    if (count != 0) count = 1;
    return count;
}
