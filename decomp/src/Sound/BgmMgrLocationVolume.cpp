#include "Sound/BgmMgrTalk.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void SoundMgr::setLocationBgmVolume(s32 frames, f32 volume)
{
    mBgmMgr->setLocationVolume(frames, volume);
}

void BgmMgr::setLocationVolume(s32 frames, f32 volume)
{
    (mVolumeFaders.at(2))->set(frames, volume);
}
