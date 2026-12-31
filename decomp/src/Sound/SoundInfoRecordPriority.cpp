#include "Sound/SoundInfoRecord.hpp"
#include "Types.hpp"

s32 nw::snd::internal::SoundInfoRecord::getPlayerPriority()
{
    u32 option;
    s32 priority;
    if (mOptions.getValue(&option, 2)) {
        priority = (u8)option;
    } else {
        priority = 64;
    }
    return priority;
}
