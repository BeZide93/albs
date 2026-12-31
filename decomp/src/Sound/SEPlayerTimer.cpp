#include "Raw.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The ticking gets faster in the last six seconds and again in the last two.
void SEPlayer::updateSwitchTimer(s32 framesLeft)
{
    s32 prevFramesLeft = mTimerFrames;
    mHeldSoundId = mTimerSoundId;
    if (prevFramesLeft <= framesLeft) return;
    mTimerFrames = framesLeft;
    if (framesLeft <= 0x3C) {
        nw::snd::SequenceSoundHandle::writeGlobalVariable(3, 2);
        return;
    }
    if (framesLeft > 0xB4) {
        nw::snd::SequenceSoundHandle::writeGlobalVariable(3, 0);
        return;
    }
    nw::snd::SequenceSoundHandle::writeGlobalVariable(3, 1);
}

void SoundMgr::playTalkSE(const sead::SafeString& name)
{
    mSEPlayer->playTalkSE(name);
}

void SEPlayer::playTalkSE(const sead::SafeString& name)
{
    if (!mIsTalkEnabled) return;
    play(name);
}
