#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Types.hpp"

void SoundHandle::extendHold(s32 frames)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->extendHold(frames);
}
