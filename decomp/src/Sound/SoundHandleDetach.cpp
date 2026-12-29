#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Types.hpp"

void SoundHandle::detach()
{
    SndObj* sndObj = mSndObj;
    if (sndObj) {
        sndObj->detachHandle(this);
        mSndObj = NULL;
        mStartInfo.mEnableFlags = 0;
    }
}
