#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/SndObjPoolPlaying.hpp"

void SoundMgr::endScreenBasedSound()
{
    m3DMgr->stopScreenBased();
    mScreenBasedFlags &= ~1;
}
