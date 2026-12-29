#include "Event/FadeBgmVolumeAction.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void BgmMgr::fadeVolume(s32 frames, f32 volume)
{
    (mVolumeFaders.at(1))->set(frames, volume);
}

// Does something only in two of the game's scenes (numbers 8 and 26 hexadecimal).
void SoundMgr::fadeBgmVolume(s32 frames, f32 volume)
{
    if (!DemoMgr::isDemoStage()) return;
    mBgmMgr->fadeVolume(frames, volume);
}

void FadeBgmVolumeAction::execute()
{
    sSoundMgr->fadeBgmVolume(mFrames, mVolume);
}
