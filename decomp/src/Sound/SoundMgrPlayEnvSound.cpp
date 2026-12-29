#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::playEnvSound(const sead::SafeString& name, SoundHandle* handle)
{
    SndObj* sndObj = mSEPlayer->play(name);
    if (!sndObj || !handle) return;
    handle->set(sndObj);
    handle->setFrontBypass(mEnvSoundMgr->mIsFrontBypassed);
}

void SoundMgr::playSEAt(const sead::SafeString& name, sead::Vector3f* position)
{
    SoundSource* soundSource = mSourceMgr->allocate(NULL);
    if (!soundSource || !soundSource->play(name)) return;
    soundSource->setPosition(*position);
}
