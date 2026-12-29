#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool EnvSoundMgr::loadGroup(const sead::SafeString& name, s32 level)
{
    s32 isLoaded;
    if (sSoundMgr->isMissing(name)) {
        isLoaded = 0;
    } else {
        s32 hasLoaded = 0;
        if ((sSoundMgr->isDataLoaded(name.cstr()) ^ 1) != 0) {
            hasLoaded = sSoundMgr->loadData(name);
            if (hasLoaded != 0) sSoundMgr->saveHeapLevel(level);
        }
        isLoaded = hasLoaded;
    }
    return isLoaded;
}

void EnvSoundMgr::executeDemo()
{

}

void EnvSoundMgr::executeExit()
{

}

void SoundHandle::setLowPassFilterFrequency(s32 frames, f32 frequency)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setLowPassFilterFrequency(frames, frequency);
}
