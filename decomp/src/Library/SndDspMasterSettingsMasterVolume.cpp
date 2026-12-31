#include "Library/SndDspInterface.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nn::snd::DspMasterSettings::setMasterVolume(f32 volume)
{
    if (!mIsInitialized) return;
    mMasterVolume = volume;
    sDspInterface.setMasterVolume(volume * mMasterVolumeScale);
}
