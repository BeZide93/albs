#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"

void SoundMgr::prepareBgm_004EA120(const sead::SafeString& name)
{
    mBgmMgr->prepare(name);
}
