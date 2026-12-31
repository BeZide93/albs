#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Types.hpp"

void BgmMgr::resumeAfterHomeMenu()
{
    if (mPlaying.mCount == 0) return;
    s32 offset = mPlaying.mOffset;
    Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
    s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
    while ((u32)(s32)bgm != (u32)end) {
        bgm->resumeAfterHomeMenu();
        bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
    }
}
