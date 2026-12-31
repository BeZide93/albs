#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::endTalk_004EC8E8()
{
    mBgmMgr->restoreAfterTalk();
    if ((u16)mTalkEndSound != 0 && (mSndObjPool->isPlayingAnyWith("SE_S_TALK_DECIDE") ^ 1) != 0) mSEPlayer->play(sead::SafeString("SE_S_TALK_END"));
    mTalkStartSound = -1;
    mPlaysSwordPutInSound = false;
    mTalkEndSound = -1;
}

void SoundMgr::holdEnvSound(const sead::SafeString& name, SoundHandle* handle)
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && !sPlayerMgr2->isPlayerState(0x62)) {
        SndObj* sndObj = mSEPlayer->hold(name);
        if (sndObj && handle) {
            handle->set(sndObj);
            handle->setFrontBypass(mEnvSoundMgr->mIsFrontBypassed);
        }
    }
}
