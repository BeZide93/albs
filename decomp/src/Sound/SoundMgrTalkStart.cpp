#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::playBgmNow(const sead::SafeString& name)
{
    mBgmMgr->playNow(name);
    mEnvSoundMgr->onBgmPlayed();
}

void SoundMgr::startTalk(bool alwaysPlaysStart, s16 playsEnd)
{
    mBgmMgr->lowerForTalk();
    s16 talkStartSound = mTalkStartSound;
    mTalkEndSound = playsEnd;
    if (talkStartSound != 0 && (talkStartSound == 1 || alwaysPlaysStart)) sSoundMgr->mSEPlayer->play(sead::SafeString(mIsTalkByAction ? "SE_S_TALK_START" : "SE_S_TALK_START_S"));
    mIsTalkByAction = false;
}
