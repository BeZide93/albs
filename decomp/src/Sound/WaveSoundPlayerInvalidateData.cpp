#include "Library/Sound/WaveSoundPlayer_50.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/WaveSoundPlayer.hpp"

void nw::snd::internal::driver::WaveSoundPlayer::invalidateData(void* start, void* end)
{
    if (mIsActive) {
        void* waveSoundFile = mWaveSoundFile;
        if (start <= waveSoundFile && waveSoundFile <= end) {
            bool wasCallbackRegistered = mIsCallbackRegistered;
            mIsFinished = true;
            if (wasCallbackRegistered) {
                nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
                mIsCallbackRegistered = false;
            }
            if (mIsStarted) mIsStarted = false;
        }
    }
}
