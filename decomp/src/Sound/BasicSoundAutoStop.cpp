#include "Sound/BasicSound.hpp"
#include "Types.hpp"

// Counts down from this many frames and then stops the sound.
void nw::snd::internal::BasicSound::setAutoStopCounter(s32 frames)
{
    mAutoStopCounter = frames;
    mAutoStopFlag = frames > 0 ? 1 : 0;
}
