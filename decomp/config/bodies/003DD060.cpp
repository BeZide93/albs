nn::os::Tick nn::snd::getSoundThreadTick()
{
    return nn::snd::SoundThread::getInstance()->getTick();
}
