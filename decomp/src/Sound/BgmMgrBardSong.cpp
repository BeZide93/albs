#include "Actor/Player/PlayerObject.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void BgmMgr::playBardSong()
{
    s32 bardSong = mBardSong;
    if (bardSong == -1) return;
    const char* soundName = sSoundMgr->getSoundName(bardSong);
    s32 soundId = sSoundMgr->getSoundId(soundName);
    if (soundId != -1 && mCanStart) playNow(soundId, false);
    s32 playedSong = mBardSong;
    s32 fanfareL = mBardFanfareL;
    if (playedSong != fanfareL && fanfareL != mBardFanfareD) {
        mPlayedBardSongs |= lsl(1, mBardSongIndex);
        mBardSongCount++;
    }
    mLastBardSong = playedSong;
    mHasPlayedBardSong = true;
}

// Pauses what is playing and plays this piece meanwhile.
void BgmMgr::interrupt(s32 soundId)
{
    if (!mCanStart) return;
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        s32 end = (s32)((u8*)this + -offset + 0x14);
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        while ((u32)(s32)bgm != (u32)end) {
            if (!bgm->mIsInterrupting) bgm->pauseForInterruption(0xA);
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
    mFlags |= 16;
    if (mCanStart) playNow(soundId, true);
    sSoundMgr->setStageSoundVolume(0xA, 0.0f);
}
