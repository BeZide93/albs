#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nn::snd::MasterSettings::callAuxCallback(s32 bus, s32* samples)
{
    if (!mIsInitialized) return;
    sDspMasterSettings.callAuxCallback(bus, samples);
}
