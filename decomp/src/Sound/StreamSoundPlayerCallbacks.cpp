#include "Sound/StreamSoundPlayer.hpp"

void nw::snd::internal::driver::StreamSoundPlayer::onBeginFrame()
{
    updateBuffer();
}

void nw::snd::internal::driver::StreamSoundPlayer::onUpdateFrame()
{
    update();
}
