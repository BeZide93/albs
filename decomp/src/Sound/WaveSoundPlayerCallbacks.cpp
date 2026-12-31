#include "Sound/SoundLink.hpp"
#include "Sound/WaveSoundPlayer.hpp"

void nw::snd::internal::driver::SoundThreadPlayerCallback::onBeginFrame()
{

}

void nw::snd::internal::driver::WaveSoundPlayer::onUpdateFrame()
{
    update();
}
