#include "Cutscene/DemoBgmTrackCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void BgmMgr::setTrackVolume(s32 trackMask, s32 frames, f32 volume)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        while ((u32)(s32)bgm != (u32)end) {
            bgm->setTrackVolume(trackMask, frames, volume);
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
}

void SoundMgr::setDemoBgmTrackVolume(s32 track, s32 frames, f32 volume)
{
    if (!DemoMgr::isDemoStage()) return;
    mBgmMgr->setTrackVolume((u16)lsl(1, track), frames, volume);
}

void DemoBgmTrackCommand::execute(DemoMgr* demoMgr)
{
    sSoundMgr->setDemoBgmTrackVolume(mTrack, mFadeFrames, mVolume);
}
