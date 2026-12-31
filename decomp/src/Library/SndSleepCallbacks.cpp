#include "Library/SndSleepCallbacks.hpp"

#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"

// Called instead of the waking up when the program is about to end.
void nn::snd::orderToWaitForFinalize()
{
    if ((sIsSndInitialized & sIsSndSleeping) == 0) return;
    sIsSndWaitingForFinalize = true;
    sIsSndSleeping = false;
    sIsSndSleepRequested = false;
    set_cp15<7, 10, 0, 4>(0);
    sSndWakeUpEvent.signal();
}
