#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::playLocationBgm(s32 fadeFrames, bool kind)
{
    sead::FixedSafeString<64> bgmName;
    EnvSoundMgr* envSoundMgr = (EnvSoundMgr*)mEnvSoundMgr->getLocationBgmName(&bgmName, kind);
    if (envSoundMgr) {
        mBgmMgr->play(bgmName, fadeFrames, true, true);
        envSoundMgr = mEnvSoundMgr;
    }
}
