#include "Sound/BgmHomeMenu.hpp"

#include "Raw.hpp"
#include "Sound/EnvSoundMgrBgm.hpp"
#include "Sound/StreamSound.hpp"
#include "Sound/StreamSoundHandleDetach.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void Bgm::resumeAfterHomeMenu()
{
    s32 streamHandle[1];
    s8 state = mStateMachine.mState;
    if (state == 2 || state == 3) {
        new (streamHandle) nw::snd::StreamSoundHandle(&mHandle);
        nw::snd::internal::StreamSound* streamSound = (nw::snd::internal::StreamSound*)field<s32>(streamHandle, 0x0);
        if (streamSound) resumeWhenInSync(streamSound->getPlaySamplePosition(), false);
        ((nw::snd::StreamSoundHandle*)streamHandle)->detachSound();
    }
}
