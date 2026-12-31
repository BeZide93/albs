#include "Raw.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool SoundMgr::playSystemSound(const sead::SafeString& name, SoundHandle* handle)
{
    s32 v = (s32)mSEPlayer->play(name);
    SndObj* sndObj = (SndObj*)v;
    if (sndObj) {
        if (handle) handle->set(sndObj);
        v = 1;
    }
    return v;
}
