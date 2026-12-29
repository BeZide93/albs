#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundPlayer; } }

// Gets the value of a Fader whenever it changes: the volume of a player.
// 0x10 bytes, as far as is known
class SoundPlayerVolumeDelegate
{
public:
    virtual void invoke(f32 volume); // 0068BB24 v00

    nw::snd::SoundPlayer** mOwner; // 4
    s32 mFunction[2]; // 8
};
