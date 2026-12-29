#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nn::snd::MasterSettings::clearAuxCallback(s32 bus)
{
    s32 v = (s32)((u8*)this + bus * 4);
    field<s32>(v, 0x14) = 0;
    field<s32>(v, 0x1C) = 0;
    sDspMasterSettings.setAuxCallback(bus, 0, 0);
}
