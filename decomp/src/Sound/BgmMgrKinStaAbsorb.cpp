#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sBgmNameKinSta;

void BgmMgr::stopFlag10000()
{
    stop(0x10000, -1, 0, false);
}

// Mother Maiamai's music changes to its second track.
void BgmMgr::startKinStaAbsorb()
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -offset + 0x14);
        while ((u32)(s32)bgm != (u32)end) {
            if (bgm->isPlaying(sead::SafeString(sBgmNameKinSta))) {
                bgm->setTrackVolume(1, 0x1E, 0.0f);
                bgm->setTrackVolume(2, 0x1E, 1.0f);
                break;
            }
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
}
