#include "Library/SndAuxReturnVolume.hpp"

#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nn::snd::setAuxReturnVolume(s32 bus, f32 volume)
{
    sMasterSettings.setAuxReturnVolume(bus, volume);
}
