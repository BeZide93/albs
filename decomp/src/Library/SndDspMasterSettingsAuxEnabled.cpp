#include "Library/SndDspInterface.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void nn::snd::DspMasterSettings::setAuxEnabled(s32 bus, bool isEnabled)
{
    mLock.enter();
    mIsAuxEnabled[bus] = isEnabled;
    sDspInterface.setAuxEnabled(bus, !isEnabled && mAuxCallbacks[bus] == 0 ? 0 : 1);
    mLock.leave();
}
