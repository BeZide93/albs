#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::playLargeThrowSound(Actor* actor, bool hasVoice)
{
    ActorBase* playerActor = actor;
    if (!playerActor) playerActor = mPlayerActor;
    if (playerActor) ((Actor*)playerActor)->playSE(sead::SafeString("SE_OBJ_PL_THROW_L"), NULL);
    if (hasVoice) playRandomVoice("SE_PV_THROW_L", NULL);
}

void SoundMgr::playThrowSound(Actor* actor, bool hasVoice)
{
    ActorBase* playerActor = actor;
    if (!playerActor) playerActor = mPlayerActor;
    if (playerActor) ((Actor*)playerActor)->playSE(sead::SafeString("SE_OBJ_PL_THROW"), NULL);
    if (hasVoice) playRandomVoice("SE_PV_THROW_S", NULL);
}

void SoundMgr::stopStageBgm()
{
    if (!mHasStageBgm) {
        mOnlyPreparesStageBgm = true;
        return;
    }
    mBgmMgr->stop(0);
}

void SoundMgr::prepareBossBgm(s32 fadeFrames)
{
    sead::FixedSafeString<64> bgmName;
    if (mEnvSoundMgr->getBossBgmName(&bgmName)) {
        mBgmMgr->stopAll(fadeFrames);
        mBgmMgr->prepare(bgmName);
    }
}
