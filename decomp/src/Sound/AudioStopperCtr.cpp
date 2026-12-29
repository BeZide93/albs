#include "Sound/AudioStopperCtr.hpp"

#include "Layout/LayoutAllocator.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/AudioStopper.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Types.hpp"

sead::AudioStopper* sead::AudioStopperCtr::initialize(sead::AudioSystem* system)
{
    sead::AudioStopper::initialize(system);
    return this;
}

void sead::AudioPlayer::stopAll(s32 fadeFrames)
{
    u32 playerNum = nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    if ((s32)playerNum != 0) {
        for (s32 i = 0; playerNum > (u32)i; i++) {
            (((nw::snd::SoundArchivePlayer&)*this).getSoundPlayer(i + 0x4000000))->stopAllSound(fadeFrames);
        }
    }
}

void sead::AudioStopperCtr::calc()
{
    s32 counter = sHardwareManager.mMasterVolume.mCounter;
    s32 frames = sHardwareManager.mMasterVolume.mFrames;
    f32 target = sHardwareManager.mMasterVolume.mTarget;
    if (counter < frames) {
        f32 origin = sHardwareManager.mMasterVolume.mOrigin;
        target = (target - origin) * (f32)counter / (f32)frames + origin;
    }
    u8 fadeState = mFadeState;
    if (fadeState == 1) {
        if (target == 0.0f) {
            mFadeState = 2;
            return;
        }
    } else if (fadeState == 2) {
        return;
    }
    if (mStopState == 1 && target == 0.0f) {
        sead::AudioPlayer* player = mSystem->mPlayer;
        sead::AudioPlayer* audioPlayer = sead::DynamicCast<sead::AudioPlayer>(player);
        audioPlayer->stopAll(0);
        mStopState = 2;
    }
}

sead::AudioStopperCtr::AudioStopperCtr()
{
    mStopState = 0;
    mFadeState = 0;
    unkC = 1.0f;
}

void sead::AudioStopperCtr::vf04()
{
    deleteObject(this);
}

bool sead::AudioStopperCtr::isStopping()
{
    bool isBusy;
    if (mStopState == 0) {
        isBusy = sead::AudioStopper::isStopping();
        if (!isBusy) return isBusy;
    }
    isBusy = true;
    return isBusy;
}
