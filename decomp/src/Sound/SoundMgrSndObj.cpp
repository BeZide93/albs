#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "System/TaskRoot.hpp"

void SoundMgr::freeSndObj(SndObj* sound)
{
    mSndObjPool->free(sound);
}
