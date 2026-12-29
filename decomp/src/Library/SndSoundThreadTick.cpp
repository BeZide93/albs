#include "Library/SndSoundThreadTick.hpp"

#include "Sound/AudioRenderer.hpp"
#include "Sound/SoundThreadProfile.hpp"

nn::os::Tick nn::snd::getSoundThreadTick()
{
    return nn::snd::SoundThread::getInstance()->getTick();
}

nn::os::Tick nn::snd::SoundThread::getTick()
{
    return mTick;
}
