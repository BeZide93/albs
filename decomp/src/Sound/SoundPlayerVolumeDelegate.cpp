#include "Sound/SoundPlayerVolumeDelegate.hpp"

#include "Raw.hpp"
#include "Types.hpp"

void SoundPlayerVolumeDelegate::invoke(f32 volume)
{
    if (mOwner == NULL) return;
    if (mFunction[0] == 0 && ((mFunction[1] & 1) == 0 || mFunction[1] == 0)) return;
    pcall<void>(mOwner, mFunction, volume);
}
