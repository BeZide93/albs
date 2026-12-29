#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

s32 nn::snd::MasterSettings::getOutputMode()
{
    return mOutputMode;
}

void nn::snd::MasterSettings::setAuxReturnVolume(s32 bus, f32 volume)
{
    if (!mIsInitialized) return;
    mAuxReturnVolumes[bus] = volume;
    sDspMasterSettings.setAuxReturnVolume(bus, volume);
}
