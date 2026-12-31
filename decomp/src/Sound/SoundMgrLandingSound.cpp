#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 SoundMgr::playLocationBgmNow(bool kind)
{
    sead::FixedSafeString<64> bgmName;
    EnvSoundMgr* envSoundMgr = (EnvSoundMgr*)mEnvSoundMgr->getLocationBgmName(&bgmName, kind);
    if (envSoundMgr) {
        mBgmMgr->playNow(bgmName);
        envSoundMgr = mEnvSoundMgr;
    }
    return (s32)envSoundMgr;
}

void SoundMgr::playHitHeadSound()
{
    if (mPlayerActor) {
        sead::FixedSafeString<64> soundName("SE_PL_HIT_HEAD");
        addMaterialToName(soundName);
        ActorBase* playerActor = mPlayerActor;
        if (playerActor) ((Actor*)playerActor)->playSE(soundName, NULL);
    }
}

void SoundMgr::playLandingSound()
{
    if (mPlayerActor) {
        sead::FixedSafeString<64> soundName("SE_PL_LANDING");
        addMaterialToName(soundName);
        ActorBase* playerActor = mPlayerActor;
        if (playerActor) ((Actor*)playerActor)->playSE(soundName, NULL);
    }
}

s32 SoundMgr::playShadowLinkSEAt(const sead::SafeString& name, sead::Vector3f* position)
{
    s32 result;
    EnemyShadowLink* shadowLink = mShadowLink;
    if (shadowLink) {
        {
            SoundHandle handle;
            handle.setPlayerId(0x4000008);
            result = mShadowLink->playSEAt(name, position, &handle);
        }
        shadowLink = (EnemyShadowLink*)result;
    }
    return (s32)shadowLink;
}
