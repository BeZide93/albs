#pragma once

#include "Types.hpp"

enum SoundEventState : u8
{
    cSoundEventState_Free = 0,
    cSoundEventState_Delayed = 1,
    cSoundEventState_Prepared = 2,
    cSoundEventState_Playing = 3,
    cSoundEventState_Ended = 4,
};
