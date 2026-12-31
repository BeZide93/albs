#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

f32 nw::snd::internal::driver::HardwareManager::getOutputVolume()
{
    s32 counter = mMasterVolume.mCounter;
    s32 frames = mMasterVolume.mFrames;
    f32 target = mMasterVolume.mTarget;
    if (counter < frames) {
        f32 origin = mMasterVolume.mOrigin;
        target = (target - origin) * (f32)counter / (f32)frames + origin;
    }
    return target;
}
