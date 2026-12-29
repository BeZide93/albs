#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Types.hpp"

void SoundHandle::addPan(f32 pan)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->addPan(pan);
}
