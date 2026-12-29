#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"

void SoundMgr::restartLocationBgm()
{
    sead::FixedSafeString<64> bgmName;
    EnvSoundMgr* envSoundMgr = (EnvSoundMgr*)mEnvSoundMgr->getBossBgmName(&bgmName);
    if (envSoundMgr) {
        envSoundMgr = (EnvSoundMgr*)mBgmMgr->isPlaying(bgmName);
        if (!envSoundMgr) {
            mBgmMgr->stopAll(0xF);
            mBgmMgr->playNow(bgmName);
            envSoundMgr = mEnvSoundMgr;
        }
    }
}
