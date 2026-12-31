#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnvSoundMgr::executeNormal()
{

}

void SoundMgr::playBgm(const sead::SafeString& name, s32 delay)
{
    mBgmMgr->play(name, delay, false, false);
    mEnvSoundMgr->onBgmPlayed();
}

void EnvSoundMgr::onBgmPlayed()
{

}

void EnvSoundMgr::executeVolcano()
{
    sSoundMgr->holdEnvSound("SE_ENV_VOLCANO", &mSound);
    bool isAttached = mSound.isAttached();
    if (isAttached) {
        f32 volume = 1.0f;
        f32 y = sPlayerMgr->mPlayerPosition->y;
        if (y <= 20.0f) volume = !(0.0f < y) ? 0.5f : volume - (20.0f - y) * 0.5f * 0.05f;
        mSound.setVolume(0, volume);
    }
}

void EnvSoundMgr::executeMountain()
{
    sSoundMgr->holdEnvSound("SE_ENV_MOUNTAIN_WIND", &mSound);
    bool isAttached = mSound.isAttached();
    if (isAttached) {
        mSound.extendHold(5);
        f32 volume = 1.0f;
        f32 y = sPlayerMgr->mPlayerPosition->y;
        if (y <= 20.0f) volume = !(0.0f < y) ? 0.5f : volume - (20.0f - y) * 0.5f * 0.05f;
        mSound.setVolume(0, volume);
    }
}
