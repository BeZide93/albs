#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"

void SoundHandle::setFrontBypass(bool isBypassed)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setFrontBypass(isBypassed);
}
