#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/Fader.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern const char* sBgmNameBardLightItemGet;
extern const char* sBgmNameBardDarkItemGetMini;

void BgmMgr::initialize()
{
    sSoundMgr->initializeSoundActor(&mSoundActor);
    sSoundMgr->initializeSoundActor(&mSoundActor);
    mSoundPlayer = sSoundMgr->getBgmSoundPlayer();
    unkC0 = (s32)sSoundMgr->getSecondSoundPlayer();
    mBardFanfareL = sSoundMgr->getSoundId(sBgmNameBardLightItemGet);
    mBardFanfareD = sSoundMgr->getSoundId(sBgmNameBardDarkItemGetMini);
}

void SoundMgr::stopBgm(const sead::SafeString& name, s32 fadeFrames)
{
    mBgmMgr->stop(name, fadeFrames);
}

void BgmMgr::stop(const sead::SafeString& name, s32 fadeFrames)
{
    s32 soundId = sSoundMgr->getSoundId(name);
    if (soundId != -1) stop(0x10000, soundId, fadeFrames, false);
}

void BgmMgr::stopAll(s32 fadeFrames)
{
    stop(0x10000, -1, fadeFrames, false);
}

void BgmMgr::pausePlaying(s32 fadeFrames)
{
    if (mPlaying.mCount != 0) {
        s32 offset = mPlaying.mOffset;
        Bgm* bgm = (Bgm*)((u8*)mPlaying.mStartEnd.mNext + -offset);
        s32 end = (s32)((u8*)this + -mPlaying.mOffset + 0x14);
        while ((u32)(s32)bgm != (u32)end) {
            bgm->pause(fadeFrames);
            bgm = (Bgm*)(field<s32>(bgm, offset + 0x4) - offset);
        }
    }
}

void BgmMgr::reset(s32 fadeFrames)
{
    for (s32 i = 0; i < 4; i++) {
        s32 faderIndex = (u8)i;
        if ((u32)faderIndex < 4) ((u32)faderIndex < (u32)mVolumeFaders.mPtrNum ? mVolumeFaders.unsafeAt(faderIndex) : NULL)->set(fadeFrames, 1.0f);
    }
    for (s32 j = 0; j < 3; j++) {
        s32 nodeIndex = (u8)j;
        if ((u32)nodeIndex < 3) ((u32)nodeIndex < (u32)mVolumeNodes.mPtrNum ? (Fader*)mVolumeNodes.unsafeAt(nodeIndex) : NULL)->set(fadeFrames, 1.0f);
    }
    resetFilters();
    ((StateMachine<EnvSoundMgr>*)&mStateMachine)->change(0);
    mIsPlayerDownEnding = false;
    mFlags = 0;
}
