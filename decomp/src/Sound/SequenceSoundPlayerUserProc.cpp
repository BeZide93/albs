#include "Sound/SequenceSoundPlayer.hpp"

void nw::snd::internal::driver::SequenceSoundPlayer::setUserProcCallback(void* callback, void* arg)
{
    mUserProcCallback = callback;
    mUserProcCallbackArg = arg;
}
